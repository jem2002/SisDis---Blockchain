# Script de Compilación - Proyecto de Minado Distribuido

# ========================================
echo "========================================"
echo "Compilando Proyecto de Minado Distribuido"
echo "========================================"
echo ""

# Verificar si existe gcc
echo "Verificando compilador GCC..."
if ! command -v gcc &> /dev/null; then
    echo "[ERROR] No se encontró gcc en el sistema."
    echo "Instala gcc con uno de estos comandos:"
    echo "  Ubuntu/Debian: sudo apt install build-essential"
    echo "  Arch: sudo pacman -S base-devel"
    echo "  Fedora: sudo dnf groupinstall 'Development Tools'"
    exit 1
fi

echo "GCC detectado: $(gcc --version | head -n1)"
echo ""

# Compilando módulo de hash personalizado
echo "Compilando módulo de hash..."
gcc -c hash.c -o hash.o
if [ $? -ne 0 ]; then
    echo "[ERROR] Falló la compilación de hash.c"
    exit 1
fi
echo "[OK] hash.o"

# Compilando coordinador (servidor)
echo "Compilando coordinador..."
gcc -c server.c -o server.o -pthread
if [ $? -ne 0 ]; then
    echo "[ERROR] Falló la compilación de server.c"
    exit 1
fi
echo "[OK] server.o"

gcc server.o hash.o -o server -lpthread
if [ $? -ne 0 ]; then
    echo "[ERROR] Falló el enlace de server"
    exit 1
fi
chmod +x server
echo "[OK] server"

# Compilando nodo de trabajo (worker)
echo "Compilando nodo de trabajo..."
gcc -c worker.c -o worker.o -pthread
if [ $? -ne 0 ]; then
    echo "[ERROR] Falló la compilación de worker.c"
    exit 1
fi
echo "[OK] worker.o"

gcc worker.o hash.o -o worker -lpthread
if [ $? -ne 0 ]; then
    echo "[ERROR] Falló el enlace de worker"
    exit 1
fi
chmod +x worker
echo "[OK] worker"

echo "========================================"
echo "¡Compilación finalizada con éxito!"
echo "========================================"
echo ""
echo "Ejecutables generados:"
echo "  ./server   - Coordinador principal (servidor)"
echo "  ./worker   - Nodo de trabajo (cliente)"
echo ""
echo "¿Cómo ejecutar?"
echo "  Terminal 1: ./server"
echo "  Terminales adicionales: ./worker"
echo ""
echo "Consulta MANUAL.md para instrucciones y detalles."
echo ""
