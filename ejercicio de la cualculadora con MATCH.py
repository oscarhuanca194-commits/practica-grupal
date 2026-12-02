import math
negrilla="\033[1m"
reset="\033[0m"
print("INGRESE LA OPERACION A REALIZAR:")
print("1 = SUMA")
print("2 = RESTA")
print("3 = MULTUPLICACIÓN")
print("4 = DIVISION")
print("5 = SENO")
print("6 = COSENO")
print("7 = TANGENTE")
print("8 = RAIZ CUADRADA")
print("9 = RAIZ CUBICA")
print("10 = POTENCIA")
print("11 = LOGARITMO BASE 10")
print("12 = LOGARITMO NEPERIANO")
x=int(input("Ingrese aqui: "))
match x:
    case 1:
        print("USTED ELIGIÓ SUMA:")
        x=float(input("Ingrese el primer número: "))
        y=float(input("Ingrese el segundo número: "))
        z=float(x+y)
        print("El resultado de la SUMA es: ", z)
    case 2:
        print("USTED ELIGIÓ RESTA:")
        x=float(input("Ingrese el primer número: "))
        y=float(input("Ingrese el segundo número: "))
        z=float(x-y)
        print("El resultado de la RESTA es: ", z)
    case 3:
        print("USTED ELIGIO MULTIPLICACIÓN")
        x=float(input("Ingrese el primer número: "))
        y=float(input("Ingrese el segundo número: "))
        z=float(x*y)
        print("El resultado de la MULTIPLICACION es: ", z)
    case 4:
        print("USTED ELIGIO DIVISION")
        x=float(input("Ingrese el primer número (Dividendo): "))
        y=float(input("Ingrese el segundo número (Divisor): "))
        if y!=0:
            z=float(x/y)
            print("El resultado de la DIVISION es: ", z)
        else:
            print(negrilla + "El Divisor no puede ser 0, (NO existe tal division)" + reset)
    case 5:
        print(negrilla + "USTED ELIGIO SENO:" + reset)
        x=float(input("Ingrese el ángulo: "))
        y=math.sin(x*math.pi/180)
        print("el SENO de: ", x, " es: ", y)
    case 6:
        print(negrilla + "USTED ELIGIO COSENO" + reset)
        x=float(input("Ingrese el ángulo: "))
        y=math.cos(math.radians(x))
        print("el COSENO de: ", x, " es: ", y)
    case 7:
        print(negrilla + "USTED ELIGIO TANGENTE" + reset)
        x=float(input("Ingrese el ángulo: "))
        if x%180==90:
            print(negrilla + "La tangente no esta definida para este ángulo" + reset)
        else:
            y=math.tan(math.radians(x))
            print("la TANGENTE de: ", x, " es: ", y)
    case 8:
        print(negrilla + "USTED ELIGIO RAIZ CUADRADA" + reset)
        x=float(input("Ingrese el número: "))
        if x>=0:
            y=float(x**(1/2))
            print("La raíz cuadrada de: ", x, " es: ", y)
        else:
            print(negrilla + "NO se puede sacar la raiz cuadrada" + reset)
    case 9:
        print(negrilla + "USTED ELIGIO RAIZ CUBICA" + reset)
        x=float(input("Ingrese el número: "))
        if x>=0:
            y=float(x**(1/3))
            print("La raíz cúbica de: ", x, " es: ", y)
        else:
            print(negrilla + "NO se puede sacar la raiz cúbica" + reset)
    case 10:
        print(negrilla + "USTED ELIGIO POTENCIA" + reset)
        x=float(input("Ingrese la base: "))
        y=float(input("Ingrese el exponente: "))
        z=float(x**y)
        print("El resultado es: ", z)
    case 11:
        print(negrilla + "USTED ELIGIO LOGARITMO EN BASE 10" + reset)
        x=float(input("Ingrese el número: "))
        if x>0:
            y=float(math.log10(x))
            print("El logaritmo en base 10 de: ", x, " es: ", y)
        else:
            print(negrilla + "NO existe la operación" + reset)
    case 12:
        print(negrilla + "USTED ELIGIO LOGARITMO NEPERIANO" + reset)
        x=float(input("Ingrese el número: "))
        if x>0:
            y=float(math.log(x))
            print("El logaritmo Neperiano de: ", x, " es: ", y)
        else:
            print(negrilla + "NO existe la operación" + reset)
    case _:
        print(negrilla + "NO EXISTE TAL OPERACION" + reset)
    