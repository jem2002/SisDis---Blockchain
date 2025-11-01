# Proyecto de Minado Distribuido - Blockchain Personalizado

**Autor:** Joshua Esteban Martínez Carvajal - 160004319

---

## Descripción
Este proyecto es un simulador de blockchain distribuido. Incluye un servidor (coordinador) y varios nodos de trabajo (workers) que colaboran para encontrar un hash con características específicas usando un algoritmo de hash propio.

## Estructura del Proyecto
- `server.c`   : Código fuente del coordinador (servidor)
- `worker.c`   : Código fuente del nodo de trabajo (cliente)
- `hash.c`     : Implementación del hash personalizado
- `custom_hash.h` : Header del hash personalizado
- `compilar.sh`: Script de compilación automatizada
- `MANUAL.md`  : Manual de uso y ejecución
- `README.md`  : Este archivo

## Compilación

Ejecuta en la terminal:
```bash
./compilar.sh
```
Esto generará los ejecutables `server` y `worker`.

## Ejecución
- Inicia el servidor:
  ```bash
  ./server
  ```
- Inicia uno o más workers (en la misma máquina o en red):
  ```bash
  ./worker
  ```

## Personalizaciones
- Algoritmo de hash propio y funciones renombradas.
- Mensajes de consola y red únicos.
- Branding y estilo en scripts y logs.
- Manual de uso (`MANUAL.md`).

## Créditos y Licencia
Proyecto realizado para la materia de Sistemas Distribuidos.