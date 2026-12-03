#!/bin/sh
if [ -z "$1" ]; then
    echo "Uso: $0 <direccion_ip>"
    exit 1
fi
IP="$1"
RESPUESTA=$(ping -n 1 -w 2000 "$IP" 2>/dev/null)
if [ $? -ne 0 ]; then
    RESPUESTA=$(ping -c 1 -W 2 "$IP" 2>/dev/null)
fi
if [ -z "$RESPUESTA" ]; then
    echo "No se pudo obtener respuesta de $IP (host inalcanzable o bloquea ICMP)."
    exit 1
fi
TTL=$(echo "$RESPUESTA" | grep -i -o "ttl=[0-9]*" | head -n 1 | cut -d'=' -f2)
if [ -z "$TTL" ]; then
    echo "No se encontró el campo TTL en la respuesta de $IP."
    exit 1
fi
if [ "$TTL" -le 64 ]; then
    SO="Linux / Unix / macOS (TTL inicial típico: 64)"
elif [ "$TTL" -le 128 ]; then
    SO="Windows (TTL inicial típico: 128)"
elif [ "$TTL" -le 255 ]; then
    SO="Dispositivo de red / Cisco / Solaris / BSD (TTL inicial típico: 255)"
else
    SO="Desconocido"
fi
echo "IP: $IP"
echo "TTL recibido: $TTL"
echo "Sistema operativo estimado: $SO"