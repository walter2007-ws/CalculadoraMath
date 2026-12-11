import 'dart:ffi';
import 'dart:io';
import 'package:ffi/ffi.dart';

class CalculoException implements Exception {
  final String mensaje;
  CalculoException(this.mensaje);
  @override
  String toString() => mensaje;
}

// Carga la libreria que compila tu native/CMakeLists.txt (add_library(calculo ...))
final DynamicLibrary _lib = Platform.isAndroid
    ? DynamicLibrary.open('libcalculo.so')
    : DynamicLibrary.process(); // iOS

// Firmas: version C -> version Dart
typedef _TxtC = Pointer<Utf8> Function(Pointer<Utf8>);
typedef _TxtDart = Pointer<Utf8> Function(Pointer<Utf8>);
typedef _DefC = Pointer<Utf8> Function(Pointer<Utf8>, Double);
typedef _DefDart = Pointer<Utf8> Function(Pointer<Utf8>, double);
typedef _EvalC = Double Function(Pointer<Utf8>, Double);
typedef _EvalDart = double Function(Pointer<Utf8>, double);

final _derivar = _lib.lookupFunction<_TxtC, _TxtDart>('calc_derivar');
final _definicion = _lib.lookupFunction<_DefC, _DefDart>('calc_definicion');
final _evaluar = _lib.lookupFunction<_EvalC, _EvalDart>('calc_evaluar');
final _error = _lib.lookupFunction<Pointer<Utf8> Function(),
    Pointer<Utf8> Function()>('calc_error');
final _liberar = _lib.lookupFunction<Void Function(Pointer<Utf8>),
    void Function(Pointer<Utf8>)>('calc_liberar');
final _pasos = _lib.lookupFunction<_TxtC, _TxtDart>('calc_pasos');

class Calculo {
  // Lee el texto devuelto por C++, lo libera y lanza excepcion si fue nullptr.
  static String _leer(Pointer<Utf8> r) {
    if (r == nullptr) throw CalculoException(_error().toDartString());
    try {
      return r.toDartString();
    } finally {
      _liberar(r);
    }
  }

  static String derivar(String expr) {
    final p = expr.toNativeUtf8();
    try {
      return _leer(_derivar(p));
    } finally {
      calloc.free(p);
    }
  }

  static String definicion(String expr, double x0) {
    final p = expr.toNativeUtf8();
    try {
      return _leer(_definicion(p, x0));
    } finally {
      calloc.free(p);
    }
  }

  static double evaluar(String expr, double x) {
    final p = expr.toNativeUtf8();
    try {
      final r = _evaluar(p, x);
      if (r.isNaN) {
        final msg = _error().toDartString();
        if (msg.isNotEmpty) throw CalculoException(msg);
      }
      return r;
    } finally {
      calloc.free(p);
    }
  }

  static String pasos(String expr) {
    final p = expr.toNativeUtf8();
    try {
      return _leer(_pasos(p));
    } finally {
      calloc.free(p);
    }
  }
}