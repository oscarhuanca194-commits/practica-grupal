# Ejercicio 17: Virtualización de Android

**Enunciado:** Virtualizar un sistema operativo móvil (Android o ios) con (VirtualBox, Qemu o Vmware).

## Procedimiento

1. Instalar VirtualBox y descargar una imagen ISO de Android-x86 desde https://www.android-x86.org/download.
2. Crear una máquina virtual de tipo Linux de 64 bits si la ISO es de 64 bits. Como punto de partida, asignar 2 GB de RAM y un disco virtual de 8 GB, si el equipo lo permite.
3. En Configuración > Almacenamiento, montar la ISO en la unidad óptica virtual.
4. Iniciar la máquina y elegir Live CD para probar Android. Para una instalación permanente, elegir Installation y seguir el instalador usando únicamente el disco virtual; crear una partición, formatear en ext4 e instalar GRUB cuando se solicite.
5. Tras instalar, apagar la máquina, retirar la ISO y arrancar de nuevo. Completar el inicio de Android.
6. Guardar en esta carpeta capturas reales de la configuración y de Android funcionando.

Guía oficial: https://www.android-x86.org/documentation/virtualbox.html

La virtualización y las capturas deben realizarse en el equipo de presentación.
