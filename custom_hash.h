
// =============================================
//  Archivo: custom_hash.h
//  Descripción: Header para funciones de hash personalizadas
//  Hash: Algoritmo de suma alternante y mezcla
// =============================================

#ifndef CUSTOM_HASH_H
#define CUSTOM_HASH_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Calcula el hash personalizado de un texto y lo devuelve en hexadecimal
void calcular_hash(const char* text, char* hex_out);

// Verifica si el hash termina con la cantidad requerida de ceros
int  hash_tiene_ceros(const char* hex_in, int trailing_zeros);

// Calcula el total de variantes posibles para el relleno
uint64_t contar_variantes(int pad_len);

// Convierte un índice a una variante de cadena usando el alfabeto definido
void indice_a_variante(uint64_t index, int length, char* out);

#ifdef __cplusplus
}
#endif

#endif
