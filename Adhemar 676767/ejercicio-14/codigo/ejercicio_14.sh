#!/bin/bash
#
# Ejercicio 14
# Crear un script .sh que reciba como argumento el nombre de una criptomoneda bitcoin o
# ethereum. Cada 10 segundos, el script debe consultar una API gratuita como CoinGecko o
# Mempool, extraer el precio actual en dólares y calcular cuánto valdría un valor de
# criptomoneda enviado como otro parámetro, si el precio sube respecto a la lectura anterior,
# debe imprimirlo en verde, si baja, en rojo.
#

# Uso: ./ejercicio_14.sh bitcoin 0.5
if [ "$#" -ne 2 ]; then
    echo "Uso: $0 bitcoin|ethereum cantidad" >&2
    exit 1
fi
moneda=$1
cantidad=$2
if [[ "$moneda" != "bitcoin" && "$moneda" != "ethereum" ]]; then
    echo "La moneda debe ser bitcoin o ethereum." >&2
    exit 1
fi
if ! [[ "$cantidad" =~ ^[0-9]+([.][0-9]+)?$ ]]; then
    echo "La cantidad debe ser un numero no negativo, por ejemplo 0.5." >&2
    exit 1
fi
for programa in curl jq awk; do
    if ! command -v "$programa" >/dev/null 2>&1; then
        echo "Falta instalar: $programa" >&2
        exit 1
    fi
done
anterior=""
while true; do
    respuesta=$(curl -fsS --max-time 10 "https://api.coingecko.com/api/v3/simple/price?ids=$moneda&vs_currencies=usd")
    precio=$(printf '%s' "$respuesta" | jq -er --arg m "$moneda" '.[$m].usd | numbers' 2>/dev/null)
    if [[ ! "$precio" =~ ^[0-9]+([.][0-9]+)?$ ]]; then
        echo "No se pudo obtener el precio; intentando de nuevo en 10 segundos." >&2
        sleep 10
        continue
    fi
    total=$(awk -v p="$precio" -v c="$cantidad" 'BEGIN {printf "%.2f", p*c}')
    color='\033[0m'
    if [ -n "$anterior" ]; then
        comparacion=$(awk -v a="$precio" -v b="$anterior" 'BEGIN {if(a>b) print 1; else if(a<b) print -1; else print 0}')
        if [ "$comparacion" = 1 ]; then color='\033[32m'; fi
        if [ "$comparacion" = -1 ]; then color='\033[31m'; fi
    fi
    printf '%b%s: $%s USD | %s monedas = $%s USD\033[0m\n' "$color" "$moneda" "$precio" "$cantidad" "$total"
    anterior=$precio
    sleep 10
done
