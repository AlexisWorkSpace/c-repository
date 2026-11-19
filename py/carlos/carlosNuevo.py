MAYORIA_DE_EDAD = 18   
PROMEDIO_ALTO = 6
PROMEDIO_MEDIO = 4


def pedir_numero(mensaje, tipo=float, minimo=None, maximo=None):
    while True:
        try:
            valor = tipo(input(mensaje).replace(",", "."))
        except ValueError:
            print("Valor inválido, ingrese un número.")
            continue
        if (minimo is not None and valor < minimo) or (maximo is not None and valor > maximo):
            print(f"El valor debe estar entre {minimo} y {maximo}.")
            continue
        return valor


def clasificar_promedio(promedio):
    if promedio >= PROMEDIO_ALTO:
        return "Promedio alto"
    if promedio >= PROMEDIO_MEDIO:
        return "Promedio medio"
    return "Promedio bajo"


def main():
    nombre = input("Ingrese su nombre: ").strip()
    apellido = input("Ingrese su apellido: ").strip()
    edad = pedir_numero("Ingrese su edad: ", int, 0, 120)
    altura = pedir_numero("Ingrese su altura (en metros): ", float, 0.3, 2.5)

    nota1 = pedir_numero("Nota primer examen: ", float, 0, 10)
    nota2 = pedir_numero("Nota segundo examen: ", float, 0, 10)
    promedio = (nota1 + nota2) / 2

    print(f"\nHola {nombre} {apellido} ({altura:.2f} m)")
    print(f"El promedio de las 2 notas es: {promedio:.2f}")
    print("Las notas son iguales" if nota1 == nota2 else "Las notas no son iguales")
    print("Usted es mayor de edad" if edad >= MAYORIA_DE_EDAD else "Usted es menor de edad")
    print(clasificar_promedio(promedio))


if __name__ == "__main__":
    main()
