#!/usr/bin/env bash
# 11.- Crear los siguientes usuarios y grupos.
# Grupos: dev, design, IA
# Usuarios:
#   - dev: juanx, maria12
#   - design: robert0, jose9, arkan1
#   - IA: hopeX, julia20, s4m, gr1c1a
# Membresias secundarias segun flechas del diagrama:
#   - hopeX -> dev y design
#   - robert0 -> IA

set -e

for grp in dev design IA; do
    getent group "$grp" >/dev/null || sudo groupadd "$grp"
done

declare -A usuarios=(
    ["juanx"]="dev"
    ["maria12"]="dev"
    ["robert0"]="design"
    ["jose9"]="design"
    ["arkan1"]="design"
    ["hopeX"]="IA"
    ["julia20"]="IA"
    ["s4m"]="IA"
    ["gr1c1a"]="IA"
)

for user in "${!usuarios[@]}"; do
    primario="${usuarios[$user]}"
    if ! id "$user" >/dev/null 2>&1; then
        sudo useradd -m -g "$primario" "$user"
    else
        sudo usermod -g "$primario" "$user"
    fi
done

sudo usermod -aG dev,design hopeX
sudo usermod -aG IA robert0

echo "Grupos y usuarios configurados correctamente."
for u in juanx maria12 robert0 jose9 arkan1 hopeX julia20 s4m gr1c1a; do
    id "$u"
done
