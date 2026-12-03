#!/bin/bash
# 12.- Generar la siguiente estructura de archivos y directorios usando la Shell de Linux (tomar nota los propietarios, grupos y atributos):
# 
# El diagrama de la estructura se encuentra en el enunciado original de la guía.

for grp in programacion desarrollo backend config disenio frontend codificacion configu; do
    groupadd -f "$grp"
done

for usr in jos123 kat3 vert4 lucck5 morX luck5 fros1 morx moxX; do
    id -u "$usr" &>/dev/null || useradd -M -s /bin/bash "$usr"
done

usermod -aG config vert4
usermod -aG disenio vert4
usermod -aG configu fros1
usermod -aG programacion vert4

mkdir -p estructura_ej12/{obj,source,css,html,code,resource}
cd estructura_ej12 || exit

touch obj/program1.ooo obj/main.oo
touch source/main.c source/generate.c source/loads.c
touch css/style.css
touch html/index.html html/dashboard.html html/login.html
touch code/process.cpp code/bsp.java code/clear.py
touch resource/image1.png resource/image2.jpeg resource/image3.gif
touch config.rc

chown jos123:programacion obj
chown jos123:desarrollo obj/program1.ooo
chown kat3:backend obj/main.oo

chown vert4:backend source
chown lucck5:backend source/main.c
chown vert4:backend source/generate.c
chown morX:programacion source/loads.c

chown luck5:disenio css
chown jos123:disenio css/style.css

chown kat3:frontend html
chown kat3:frontend html/index.html
chown luck5:frontend html/dashboard.html
chown vert4:frontend html/login.html

chown fros1:codificacion code
chown luck5:programacion code/process.cpp
chown jos123:programacion code/bsp.java
chown fros1:programacion code/clear.py

chown morx:disenio resource
chown fros1:programacion resource/image1.png
chown kat3:disenio resource/image2.jpeg
chown moxX:disenio resource/image3.gif

chown vert4:configu config.rc

chmod 777 obj
chmod 775 obj/program1.ooo
chmod 764 obj/main.oo

chmod 744 source
chmod 770 source/main.c
chmod 755 source/generate.c
chmod 665 source/loads.c

chmod 756 css
chmod 534 css/style.css

chmod 755 html
chmod 666 html/index.html
chmod 764 html/dashboard.html
chmod 655 html/login.html

chmod 556 code
chmod 766 code/process.cpp
chmod 766 code/bsp.java
chmod 765 code/clear.py

chmod 732 resource
chmod 654 resource/image1.png
chmod 567 resource/image2.jpeg
chmod 654 resource/image3.gif
chmod 724 config.rc
ls -laR
