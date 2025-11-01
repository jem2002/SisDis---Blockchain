#include <stdbool.h>
#include "custom_hash.h"
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <stdint.h>

#define PRIME_A 1000000007ULL
#define PRIME_B 1000000009ULL
#define PRIME_C 999999937ULL
#define COMBO_CAP 1000000000000ULL

static const char SYMBOLS[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
static const int SYMBOLS_LEN = 62;

// Rotación a la izquierda de 64 bits
static inline uint64_t rotl64(uint64_t x, int r) {
    return (x << r) | (x >> (64 - r));
}

void calcular_hash(const char* text, char* hex_out) {
    // Hash de suma alternante: suma posiciones pares, resta impares, mezcla con XOR y rotaciones
    uint64_t hash = 0xABCDEF1234567890ULL;
    size_t len = strlen(text);
    int64_t alterna = 0;
    for (size_t i = 0; i < len; ++i) {
        if (i % 2 == 0) {
            alterna += (unsigned char)text[i];
        } else {
            alterna -= (unsigned char)text[i];
        }
        // Mezcla: rotar a la izquierda y XOR
        hash ^= ((uint64_t)text[i] << (i % 8));
        hash = rotl64(hash, 3);
    }
    hash ^= (uint64_t)alterna;
    hash ^= (uint64_t)len << 16;
    // Un paso extra de mezcla
    hash = (hash ^ (hash >> 33)) * 0xff51afd7ed558ccdULL;
    hash = (hash ^ (hash >> 29)) * 0xc4ceb9fe1a85ec53ULL;
    hash ^= (hash >> 32);
    sprintf(hex_out, "%llx", (unsigned long long)hash);
}

// Verifica si el hash termina con la cantidad requerida de ceros
int hash_tiene_ceros(const char* hex_in, int trailing_zeros) {
    if (trailing_zeros <= 0) return 1;
    int n = (int)strlen(hex_in);
    if (n < trailing_zeros) return 0;
    int start = n - trailing_zeros;
    for (int i = 0; i < trailing_zeros; i++) {
        if (hex_in[start + i] != '0') return 0;
    }
    return 1;
}

// Calcula el total de combinaciones posibles para el relleno
uint64_t contar_variantes(int pad_len) {
    if (pad_len <= 0) return 1ULL;
    uint64_t total = 1ULL;
    for (int i = 0; i < pad_len; i++) {
        total *= (uint64_t)SYMBOLS_LEN;
        if (total > COMBO_CAP) return COMBO_CAP;
    }
    return total;
}

// Convierte un índice a una variante de cadena usando el alfabeto definido
void indice_a_variante(uint64_t index, int length, char* out) {
    for (int pos = length - 1; pos >= 0; pos--) {
        out[pos] = SYMBOLS[index % (uint64_t)SYMBOLS_LEN];
        index /= (uint64_t)SYMBOLS_LEN;
    }
    out[length] = '\0';
}
