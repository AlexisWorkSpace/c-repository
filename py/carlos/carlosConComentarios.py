# CORRECCIÓN GENERAL: en Python, los nombres en MAYÚSCULAS se reservan por convención (PEP 8)
# para CONSTANTES (valores que nunca cambian). Las variables normales van en minúscula
# con guiones bajos (snake_case): nombre, apellido, edad, altura...
NOMBRE = input("Ingrese su nombre: ")
APELLIDO = input("Ingrese su apellido: ")
# CORRECCIÓN: si el usuario escribe algo que no es un número (ej: "veinte"), int() lanza
# ValueError y el programa se cierra. Conviene validar la entrada (ver correcciones.py).
EDAD = int(input("Ingrese su edad: "))
# CORRECCIÓN: conviene aclarar la unidad en el mensaje (ej: "en metros"), si no el usuario
# puede escribir 175 en vez de 1.75. Además ALTURA se pide pero nunca se usa.
ALTURA = float(input("Ingrese su altura: "))
# CORRECCIÓN: esta línea no hace nada. input() ya devuelve un str, y además el resultado
# de str() no se guarda en ninguna variable. Los paréntesis dobles también sobran. Se puede borrar.
str((NOMBRE))
# CORRECCIÓN: ESTUDIA y TRABAJA se definen pero nunca se usan. Si no se usan, sobran.
# Si se quieren usar, deberían pedírsele al usuario en vez de estar fijos en el código.
ESTUDIA = True
TRABAJA = False
nota1 = float(input("NOTA PRIMER EXAMEN: "))
nota2 = float(input("NOTA SEGUNDO EXAMEN: "))
# CORRECCIÓN: el nombre es engañoso: esto es la SUMA de las notas, no el promedio.
# Se puede calcular directamente: promedio = (nota1 + nota2) / 2
promedio_de_las_2_notas = nota1 + nota2
promedio_final = promedio_de_las_2_notas / 2
# CORRECCIÓN: los paréntesis alrededor de promedio_final sobran. Mejor usar un f-string
# para controlar los decimales: print(f"El promedio de las 2 notas es: {promedio_final:.2f}")
print("El promedio de las 2 notas es: " , (promedio_final))
# CORRECCIÓN (estilo): dejar espacios alrededor de los operadores: nota1 == nota2
if nota1==nota2:
    print("Las notas son iguales")
else:
    # ERROR: esta línea divide nota1 por nota2 y PISA el valor de nota1 sin ningún motivo.
    # Además, si nota2 es 0 el programa se rompe con ZeroDivisionError. Hay que borrarla.
    nota1/=nota2
    # CORRECCIÓN (estilo): mantener mayúscula inicial igual que en los otros mensajes.
    print("las notas no son iguales")
# ERROR: la edad YA se pidió al principio (EDAD). Volver a pedirla es redundante y molesto
# para el usuario. Además "Edad" y "EDAD" son variables DISTINTAS (Python distingue
# mayúsculas de minúsculas), lo que se presta a confusión. Usar la edad ya pedida.
Edad = int(input("Coloque su edad: "))
# CORRECCIÓN (estilo): espacios alrededor del operador: Edad >= 18
if Edad>=18:
    # CORRECCIÓN (estilo): no se deja espacio entre print y el paréntesis: print("...")
    print ("Usted es mayor de edad")
else:
        # ERROR: indentación de 8 espacios; lo estándar son 4 en todo el archivo.
        # ERROR: "Edad<18" es una comparación suelta que no hace nada (su resultado se descarta).
        # El else ya implica que la edad es menor a 18, no hace falta ponerlo. Si se quisiera
        # poner una condición, se usaría elif Edad < 18: (pero acá no es necesario).
        Edad<18
        print("Usted es menor de edad")
# BIEN: el uso de if/elif/else está correcto, el orden de las condiciones es el adecuado.
if promedio_final>=6:
    print("Promedio alto")
# CORRECCIÓN (estilo): inconsistencia de mayúsculas: "Promedio Medio" vs "promedio bajo".
elif promedio_final>=4:
    print("Promedio Medio")
else:
    print("promedio bajo")
# SUGERENCIA: se pide nombre y apellido pero nunca se muestran. Se podría saludar al usuario,
# por ejemplo: print(f"Hola {nombre} {apellido}")
