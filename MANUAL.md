# MANUAL DE USO - Proyecto de Minado Distribuido

## Descripción
Este proyecto es un simulador de blockchain distribuido. Incluye un servidor coordinador y varios nodos de trabajo (workers) que colaboran para encontrar un hash con ciertas características.

## Compilación

1. Abre una terminal en la carpeta del proyecto.
2. Ejecuta el script de compilación:
   
   ```bash
   ./compilar.sh
   ```
   
   Esto generará los ejecutables `server` y `worker`.

## Ejecución

- **Servidor:**
  
  ```bash
  ./server
  ```
  
  El servidor pedirá los parámetros de la búsqueda y esperará conexiones de los workers.

- **Worker (nodo de trabajo):**
  
  ```bash
  ./worker
  ```
  
  Puedes ejecutar varios workers en diferentes terminales o máquinas (ajustando la IP si es necesario).

## Parámetros
- **Texto de relleno:** Cadena alfanumérica que se usará para generar variantes.
- **Ceros requeridos:** Número de ceros consecutivos al final del hash buscado.
- **Nodos de trabajo:** Cantidad de workers que participarán en la búsqueda.

## Detalle del Algoritmo de Hash Personalizado

El hash utilizado en este proyecto **no es criptográficamente seguro** y fue diseñado únicamente con fines didácticos y experimentales. Su funcionamiento es el siguiente:

- Realiza una suma alternante de los caracteres del texto: suma los valores ASCII en posiciones pares y resta los de posiciones impares.
- Mezcla el resultado con operaciones XOR y rotaciones de bits para aumentar la dispersión.
- Aplica pasos adicionales de mezcla usando multiplicaciones con primos grandes y desplazamientos.
- El resultado final se presenta en formato hexadecimal.

> **Nota:** Este algoritmo NO debe usarse en aplicaciones reales donde la seguridad sea importante. Su propósito es ilustrar conceptos de manipulación de datos y búsqueda distribuida.

## Notas adicionales
- El archivo `Archivo.txt` debe existir en la carpeta del proyecto o se usará un texto por defecto.
- Los mensajes y logs han sido personalizados para este proyecto.
- Puedes modificar los parámetros y el hash en el código fuente para experimentar.

## Autor
Joshua Esteban Martínez Carvajal
