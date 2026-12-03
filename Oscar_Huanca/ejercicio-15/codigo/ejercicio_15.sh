#!/bin/bash
# 15.- Crear un script .sh que monitoree constantemente el uso de la memoria RAM del sistema, si el porcentaje de la memoria usada supera el 85%, el script debe:
# 
# • Identificar cual es el proceso que más memoria está consumiendo en ese momento (excluyendo procesos críticos del sistema).
# • Guardar en un archivo de registro (alerta_ram.log) la fecha, la hora, el nombre del proceso y su PID.
# • Mostrar una alerta en pantalla preguntando al usuario si desea finalizar dicho proceso (kill -9) con un tiempo límite de 5 segundos para responder (read –t 5).

LOG_FILE="alerta_ram.log"

while true; do
    MEM_USO=$(free | awk '/Mem:/ {printf "%.0f", $3/$2 * 100}')
    if [ "$MEM_USO" -gt 85 ]; then
        PROCESO_INFO=$(ps -u "$USER" -o pid,comm,%mem --sort=-%mem | awk 'NR==2 {print $1, $2, $3}')
        PID=$(echo "$PROCESO_INFO" | awk '{print $1}')
        NOMBRE=$(echo "$PROCESO_INFO" | awk '{print $2}')
        PORC_PROC=$(echo "$PROCESO_INFO" | awk '{print $3}')
        FECHA_HORA=$(date "+%Y-%m-%d %H:%M:%S")

        echo "[$FECHA_HORA] RAM: ${MEM_USO}% | Proceso: $NOMBRE (PID: $PID - ${PORC_PROC}%)" >> "$LOG_FILE"

        echo "ALERTA: Memoria RAM al ${MEM_USO}%!"
        echo "Proceso con mayor consumo: $NOMBRE (PID: $PID - ${PORC_PROC}%)"
        read -t 5 -p "Desea finalizar este proceso con kill -9? (s/n) [5s]: " RESPUESTA
        echo ""

        if [[ "$RESPUESTA" == "s" || "$RESPUESTA" == "S" ]]; then
            kill -9 "$PID" 2>/dev/null && echo "Proceso $PID finalizado." || echo "No se pudo finalizar."
        else
            echo "Tiempo agotado o cancelado."
        fi
        break
    fi
    sleep 2
done
