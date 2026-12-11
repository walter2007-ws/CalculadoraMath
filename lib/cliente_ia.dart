import 'dart:convert';
import 'dart:typed_data';
import 'package:http/http.dart' as http;

class ClienteIA {
  ClienteIA({
    this.url,
    this.apiKey,
    this.modelo = 'gemini-3.5-flash-lite',
  });

  // Si usas tu propio backend, pasa aqui su URL y deja apiKey vacia.
  final String? url;
  final String? apiKey;
  final String modelo;

  static const _prompt =
      'Eres un OCR matematico. Se te da la imagen de UNA funcion de x. '
      'Responde SOLO con la expresion en texto plano, sin explicaciones, sin LaTeX, '
      "sin comillas y sin 'f(x)='. Sintaxis permitida: variable x, numeros, "
      '+ - * / ^, parentesis, constantes pi y e, y las funciones '
      'sin cos tan cot asin acos atan acot ln log exp sqrt abs. '
      'Escribe la multiplicacion explicita con * y las raices como sqrt(...). '
      'Si la imagen no contiene una funcion legible, responde exactamente: ERROR';

  Future<String> imagenAExpresion(
    Uint8List bytes, {
    String mediaType = 'image/jpeg',
  }) async {
    final clave = apiKey ?? '';
    final usaGoogle = url == null;
    if (usaGoogle && clave.isEmpty) {
      throw Exception(
          'Falta la API key. Ejecuta con --dart-define=GEMINI_API_KEY=tu_clave');
    }

    final destino = url ??
        'https://generativelanguage.googleapis.com/v1beta/models/$modelo:generateContent';

    final http.Response resp;
    try {
      resp = await http
          .post(
            Uri.parse(destino),
            headers: {
              'content-type': 'application/json',
              if (clave.isNotEmpty) 'x-goog-api-key': clave,
            },
            body: jsonEncode({
              'system_instruction': {
                'parts': [
                  {'text': _prompt}
                ]
              },
              'contents': [
                {
                  'role': 'user',
                  'parts': [
                    {
                      'inline_data': {
                        'mime_type': mediaType,
                        'data': base64Encode(bytes),
                      }
                    },
                    {'text': 'Transcribe la funcion.'},
                  ],
                }
              ],
              'generationConfig': {
                'temperature': 0,
                // margen amplio: los modelos con "razonamiento" gastan tokens
                // internos y con un limite bajo pueden devolver texto vacio
                'maxOutputTokens': 2000,
              },
            }),
          )
          .timeout(const Duration(seconds: 40));
    } catch (e) {
      throw Exception('No se pudo conectar con el servidor: $e');
    }

    dynamic data;
    try {
      data = jsonDecode(utf8.decode(resp.bodyBytes));
    } catch (_) {
      throw Exception('Respuesta no valida del servidor (HTTP ${resp.statusCode})');
    }

    if (resp.statusCode != 200) {
      String? msg;
      if (data is Map && data['error'] is Map) {
        msg = data['error']['message']?.toString();
      }
      if (resp.statusCode == 429) {
        throw Exception('Limite de peticiones alcanzado, espera un momento. ${msg ?? ''}');
      }
      throw Exception(
          'Error del servidor (${resp.statusCode})${msg != null ? ': $msg' : ''}');
    }

    // Extraer el texto de candidates[0].content.parts[*].text
    var texto = '';
    final candidatos = data is Map ? data['candidates'] : null;
    if (candidatos is List && candidatos.isNotEmpty) {
      final partes = candidatos[0]?['content']?['parts'];
      if (partes is List) {
        texto = partes
            .map((p) => p is Map && p['text'] is String ? p['text'] as String : '')
            .join();
      }
    }

    // limpiar bloques de codigo y "f(x) = ..." por si la IA los agrega
    texto = texto.replaceAll('`', '').trim();
    final i = texto.indexOf('=');
    if (i != -1) texto = texto.substring(i + 1).trim();

    if (texto.isEmpty || texto == 'ERROR') {
      throw Exception('No se pudo leer una funcion en la imagen');
    }
    return texto;
  }
}