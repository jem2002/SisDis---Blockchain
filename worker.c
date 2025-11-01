#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <time.h>
#include <stdint.h>
#include "custom_hash.h"

#define SERVER_PORT 8888
#define BUFFER_SIZE 1024
#define MAX_TEXT 256
#define TIME_LIMIT_SECONDS 600

int g_should_stop = 0;
pthread_mutex_t g_mutex = PTHREAD_MUTEX_INITIALIZER;

void* listen_server(void* param);
void find_solution(int sock,
                    const char* base_text,
                    const char* pad_text,
                    int zero_count,
                    uint64_t range_start,
                    uint64_t range_end);

int main(int argc, char* argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char server_ip[50] = "127.0.0.1";
    int nread;

    if (argc > 1) {
        strcpy(server_ip, argv[1]);
    }

    printf("=== NODO DE TRABAJO: MINERÍA PERSONALIZADA ===\n");
    printf("Intentando conexión con el servidor %s:%d...\n", server_ip, SERVER_PORT);

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error al crear socket");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);

    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        printf("Direccion invalida / no soportada\n");
        return 1;
    }

    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error al conectar con el servidor");
        printf("Asegurese de que el servidor este ejecutandose.\n");
        return 1;
    }

    printf("¡Conexión establecida con el servidor!\n");

    nread = recv(sock, buffer, BUFFER_SIZE - 1, 0);
    if (nread <= 0) {
        printf("Error al recibir configuracion\n");
        close(sock);
        return 1;
    }
    buffer[nread] = '\0';

    char base_text[MAX_TEXT];
    char pad_text[MAX_TEXT];
    int zero_count;
    uint64_t range_start, range_end;

    char* tok = strtok(buffer, "|");
    if (tok == NULL || strcmp(tok, "CONFIG") != 0) {
        printf("Error: Mensaje de configuracion invalido\n");
        close(sock);
        return 1;
    }

    tok = strtok(NULL, "|");
    strcpy(base_text, tok ? tok : "");

    tok = strtok(NULL, "|");
    strcpy(pad_text, tok ? tok : "");

    tok = strtok(NULL, "|");
    zero_count = tok ? atoi(tok) : 0;

    tok = strtok(NULL, "|");
    range_start = tok ? strtoull(tok, NULL, 10) : 0ULL;

    tok = strtok(NULL, "|");
    range_end = tok ? strtoull(tok, NULL, 10) : 0ULL;

    printf("\n--- Parámetros recibidos del servidor ---\n");
    printf("Base: %s\n", base_text);
    printf("Relleno inicial: %s\n", pad_text);
    printf("Ceros al final requeridos: %d\n", zero_count);
    printf("Rango de búsqueda: [%llu - %llu]\n",
        (unsigned long long)range_start,
        (unsigned long long)range_end);
    printf("Combinaciones a intentar: %llu\n\n",
        (unsigned long long)(range_end - range_start + 1));

    pthread_t th;
    pthread_create(&th, NULL, listen_server, (void*)(intptr_t)sock);
    pthread_detach(th);

    printf("Comenzando proceso de minado...\n\n");
    find_solution(sock, base_text, pad_text, zero_count, range_start, range_end);

    sleep(2);

    close(sock);
    pthread_mutex_destroy(&g_mutex);

    printf("\nNodo de trabajo finalizado.\n");
    return 0;
}

void* listen_server(void* param) {
    int sock = (int)(intptr_t)param;
    char buffer[BUFFER_SIZE];
    int nread;

    while ((nread = recv(sock, buffer, BUFFER_SIZE - 1, 0)) > 0) {
        buffer[nread] = '\0';
        if (strcmp(buffer, "DETENER") == 0) {
            pthread_mutex_lock(&g_mutex);
            g_should_stop = 1;
            pthread_mutex_unlock(&g_mutex);
            printf("\n[AVISO SERVIDOR] Proceso detenido: otro nodo encontró la solución.\n");
            break;
        }
    }
    return NULL;
}

void find_solution(int sock,
                    const char* base_text,
                    const char* pad_text,
                    int zero_count,
                    uint64_t range_start,
                    uint64_t range_end) {
    char full_text[BUFFER_SIZE];
    char variant[MAX_TEXT];
    char hash_hex[BUFFER_SIZE];
    char msg[BUFFER_SIZE];
    int pad_len = (int)strlen(pad_text);
    uint64_t attempts = 0;
    uint64_t last_progress = 0;
    time_t t_start = time(NULL);
    time_t t_now;
    int found = 0;

    for (uint64_t nonce = range_start; nonce <= range_end; ++nonce) {
        pthread_mutex_lock(&g_mutex);
        int stop = g_should_stop;
        pthread_mutex_unlock(&g_mutex);
        if (stop) {
            printf("Proceso de minado interrumpido por el servidor.\n");
            break;
        }

        t_now = time(NULL);
        if (difftime(t_now, t_start) > TIME_LIMIT_SECONDS) {
            printf("\nTiempo máximo de minado alcanzado (%d segundos).\n", TIME_LIMIT_SECONDS);
            break;
        }

        indice_a_variante(nonce, pad_len, variant);
        sprintf(full_text, "%s%s", base_text, variant);
        calcular_hash(full_text, hash_hex);

        if (hash_tiene_ceros(hash_hex, zero_count)) {
            printf("\n>>> ¡SOLUCIÓN ENCONTRADA! <<<\n");
            printf("Nonce encontrado: %llu\n", (unsigned long long)nonce);
            printf("Relleno usado: %s\n", variant);
            printf("Texto minado: %s\n", full_text);
            printf("Hash resultante: %s\n", hash_hex);

            snprintf(msg, sizeof(msg), "ENCONTRADO|%s|%llu", hash_hex, (unsigned long long)nonce);
            send(sock, msg, strlen(msg), 0);
            found = 1;
            break;
        }

        ++attempts;
        if (attempts - last_progress >= 10000) {
            double pct = ((double)(nonce - range_start) / (double)(range_end - range_start + 1)) * 100.0;
            printf("Avance: %.2f%% | Intentos: %llu | Último hash: %s\n",
                    pct, (unsigned long long)attempts, hash_hex);
            last_progress = attempts;
        }
    }

    if (!found) {
        pthread_mutex_lock(&g_mutex);
        int stop = g_should_stop;
        pthread_mutex_unlock(&g_mutex);

        if (!stop) {
            printf("\nRango agotado: no se halló solución en este nodo.\n");
            printf("Intentos realizados: %llu\n", (unsigned long long)attempts);
            snprintf(msg, sizeof(msg), "SIN_EXITO");
            send(sock, msg, strlen(msg), 0);
        }
    }

    t_now = time(NULL);
    printf("Tiempo total de ejecución: %.0f segundos\n", difftime(t_now, t_start));
}
