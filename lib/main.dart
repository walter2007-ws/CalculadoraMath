import 'package:flutter/material.dart';
import 'calculo.dart';
import 'dart:typed_data';
import 'package:image_picker/image_picker.dart';
import 'package:flutter_image_compress/flutter_image_compress.dart';
import 'cliente_ia.dart';


void main() => runApp(const MaterialApp(home: Prueba()));

class Prueba extends StatefulWidget {
  const Prueba({super.key});
  @override
  State<Prueba> createState() => _PruebaState();
}

class _PruebaState extends State<Prueba> {
  final _ctrl = TextEditingController(text: 'x^3 + 2x');
  String _salida = '';

  void _ejecutar(String Function(String) accion) {
    try {
      setState(() => _salida = accion(_ctrl.text));
    } on CalculoException catch (e) {
      setState(() => _salida = 'Error: $e');
    }
  }

  bool _leyendo = false;

  Future<void> _leerImagen(ImageSource fuente) async {
    final foto = await ImagePicker().pickImage(source: fuente);
    if (foto == null) return;

    setState(() { _leyendo = true; _salida = 'Leyendo imagen...'; });
    try {
      final Uint8List? bytes = await FlutterImageCompress.compressWithFile(
        foto.path, minWidth: 1500, minHeight: 1500, quality: 80,
      );
      if (bytes == null) throw Exception('No se pudo procesar la imagen');

      final expr = await ClienteIA(
        apiKey: const String.fromEnvironment('GEMINI_API_KEY'),
      ).imagenAExpresion(bytes);

      _ctrl.text = expr;                 // el usuario puede corregirlo
      setState(() => _salida = 'Expresion leida: $expr\nRevisala y pulsa Derivar.');
    } catch (e) {
      setState(() => _salida = 'Error: $e');
    } finally {
      setState(() => _leyendo = false);
    }
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(title: const Text('Derivadas')),
      body: Padding(
        padding: const EdgeInsets.all(16),
        child: SingleChildScrollView(
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: [
              TextField(
                controller: _ctrl,
                decoration: const InputDecoration(labelText: 'f(x)'),
              ),
              const SizedBox(height: 12),
              Wrap(spacing: 8, children: [
                ElevatedButton(
                  onPressed: () => _ejecutar(Calculo.derivar),
                  child: const Text('Derivar'),
                ),
                ElevatedButton(
                  onPressed: () => _ejecutar((e) => Calculo.definicion(e, 0.5)),
                  child: const Text('Por definición (x=0.5)'),
                ),
                ElevatedButton(
                  onPressed: () => _ejecutar(Calculo.pasos),
                  child: const Text('Paso a paso'),
                ),
                ElevatedButton.icon(
                  onPressed: _leyendo ? null : () => _leerImagen(ImageSource.camera),
                  icon: const Icon(Icons.camera_alt),
                  label: const Text('Foto'),
                ),
                ElevatedButton.icon(
                  onPressed: _leyendo ? null : () => _leerImagen(ImageSource.gallery),
                  icon: const Icon(Icons.photo),
                  label: const Text('Galería'),
                ),
              ]),
              const SizedBox(height: 16),
              SingleChildScrollView(
                scrollDirection: Axis.horizontal,
                child: Text(_salida, style: const TextStyle(fontFamily: 'monospace')),
              ),
            ],
          ),
        ),
      ),
    );
  }
}