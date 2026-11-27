#include <stdio.h>
#include <string.h>

#define MAX_EQUIPOS 20
#define MAX_NOMBRE  21   /* 20 caracteres + '\0' */
#define MAX_LINEA   100

char nombres[MAX_EQUIPOS][MAX_NOMBRE];
int  puntos[MAX_EQUIPOS];
int  jugados[MAX_EQUIPOS];
int  ganados[MAX_EQUIPOS];
int  empatados[MAX_EQUIPOS];
int  perdidos[MAX_EQUIPOS];
int  golesFavor[MAX_EQUIPOS];
int  golesContra[MAX_EQUIPOS];
int  diferencia[MAX_EQUIPOS];
int  cantidadEquipos = 0;

void quitarSaltoDeLinea(char texto[]);
void inicializarEquipo(int i, char nombre[]);
void leerEquipos(void);
int  buscarEquipo(char nombre[]);
void registrarResultado(int i, int golesHechos, int golesRecibidos);
void leerPartidos(void);
int  vaAntes(int a, int b);
void intercambiarEnteros(int arreglo[], int a, int b);
void intercambiarEquipos(int a, int b);
void ordenarTabla(void);
void imprimirSeparador(void);
void mostrarTabla(void);

int main(void){
    leerEquipos();

    if (cantidadEquipos > 0){
        leerPartidos();
        ordenarTabla();
        mostrarTabla();
    }
    else
        printf("No hay equipos para mostrar.\n");

    return 0;
}

void quitarSaltoDeLinea(char texto[]){
    int i = 0;

    while (texto[i] != '\0')
        if (texto[i] == '\n' || texto[i] == '\r')
            texto[i] = '\0';
        else
            i++;
}


void inicializarEquipo(int i, char nombre[]){
    strncpy(nombres[i], nombre, MAX_NOMBRE - 1);
    nombres[i][MAX_NOMBRE - 1] = '\0';

    puntos[i]      = 0;
    jugados[i]     = 0;
    ganados[i]     = 0;
    empatados[i]   = 0;
    perdidos[i]    = 0;
    golesFavor[i]  = 0;
    golesContra[i] = 0;
    diferencia[i]  = 0;
}


void leerEquipos(void){
    FILE *archivo;
    char linea[MAX_LINEA];

    archivo = fopen("equipos.txt", "r");

    if (archivo == NULL){
        printf("Error: no se pudo abrir equipos.txt\n");
    }
    else
        while (cantidadEquipos < MAX_EQUIPOS && fgets(linea, MAX_LINEA, archivo) != NULL){
            quitarSaltoDeLinea(linea);

            if (strlen(linea) > 0){
                inicializarEquipo(cantidadEquipos, linea);
                cantidadEquipos++;
            }
        }
        fclose(archivo);
}

int buscarEquipo(char nombre[]){
    int i = 0;
    int posicion = -1;

    while (i < cantidadEquipos && posicion == -1){
        if (strcmp(nombres[i], nombre) == 0)
            posicion = i;
        i++;
    }

    return posicion;
}

void registrarResultado(int i, int golesHechos, int golesRecibidos){
    jugados[i]     = jugados[i] + 1;
    golesFavor[i]  = golesFavor[i] + golesHechos;
    golesContra[i] = golesContra[i] + golesRecibidos;
    diferencia[i]  = golesFavor[i] - golesContra[i];

    if (golesHechos > golesRecibidos){
        ganados[i] = ganados[i] + 1;
        puntos[i]  = puntos[i] + 3;
    }
    else if (golesHechos == golesRecibidos){
        empatados[i] = empatados[i] + 1;
        puntos[i]    = puntos[i] + 1;
    }
    else
        perdidos[i] = perdidos[i] + 1;
}

void leerPartidos(void){
    FILE *archivo;
    char linea[MAX_LINEA];
    char local[MAX_NOMBRE];
    char visitante[MAX_NOMBRE];
    int golesLocal;
    int golesVisitante;
    int posLocal;
    int posVisitante;

    archivo = fopen("partidos.txt", "r");

    if (archivo == NULL)
        printf("Error: no se pudo abrir partidos.txt\n");
    else{
        while (fgets(linea, MAX_LINEA, archivo) != NULL){
            quitarSaltoDeLinea(linea);

            if (linea[0] != '-' && strlen(linea) > 0){
                if (sscanf(linea, "%20[^,],%20[^,],%d,%d",
                           local, visitante, &golesLocal, &golesVisitante) == 4)
                {
                    posLocal     = buscarEquipo(local);
                    posVisitante = buscarEquipo(visitante);

                    if (posLocal != -1 && posVisitante != -1){
                        registrarResultado(posLocal, golesLocal, golesVisitante);
                        registrarResultado(posVisitante, golesVisitante, golesLocal);
                    }
                    else
                        printf("Aviso: partido con equipo desconocido -> %s\n", linea);
                }
            }
        }
        fclose(archivo);
    }
}


int vaAntes(int a, int b){
    int resultado = 0;

    if (puntos[a] != puntos[b])
        resultado = (puntos[a] > puntos[b]);
    else if (diferencia[a] != diferencia[b])
        resultado = (diferencia[a] > diferencia[b]);
    else if (golesFavor[a] != golesFavor[b])
        resultado = (golesFavor[a] > golesFavor[b]);
    else
        resultado = (ganados[a] > ganados[b]);
    return resultado;
}

void intercambiarEnteros(int arreglo[], int a, int b){
    int temporal;

    temporal   = arreglo[a];
    arreglo[a] = arreglo[b];
    arreglo[b] = temporal;
}


void intercambiarEquipos(int a, int b){
    char nombreTemporal[MAX_NOMBRE];

    strcpy(nombreTemporal, nombres[a]);
    strcpy(nombres[a], nombres[b]);
    strcpy(nombres[b], nombreTemporal);

    intercambiarEnteros(puntos, a, b);
    intercambiarEnteros(jugados, a, b);
    intercambiarEnteros(ganados, a, b);
    intercambiarEnteros(empatados, a, b);
    intercambiarEnteros(perdidos, a, b);
    intercambiarEnteros(golesFavor, a, b);
    intercambiarEnteros(golesContra, a, b);
    intercambiarEnteros(diferencia, a, b);
}

void ordenarTabla(void){
    int i;
    int j;

    for (i = 0; i < cantidadEquipos - 1; i++)
        for (j = 0; j < cantidadEquipos - 1 - i; j++)
            if (vaAntes(j + 1, j))
                intercambiarEquipos(j, j + 1);
}

void imprimirSeparador(void){
    printf("+-----+----------------------+-----+-----+-----+-----+-----+-----+-----+------+\n");
}

void mostrarTabla(void){
    int i;

    printf("\n%45s\n", "TABLA DE POSICIONES");
    imprimirSeparador();
    printf("| %3s | %-20s | %3s | %3s | %3s | %3s | %3s | %3s | %3s | %4s |\n",
           "#", "EQUIPO", "PT", "PJ", "PG", "PE", "PP", "GF", "GC", "DG");
    imprimirSeparador();

    for (i = 0; i < cantidadEquipos; i++){
        printf("| %3d | %-20s | %3d | %3d | %3d | %3d | %3d | %3d | %3d | ",
               i + 1,
               nombres[i],
               puntos[i],
               jugados[i],
               ganados[i],
               empatados[i],
               perdidos[i],
               golesFavor[i],
               golesContra[i]);

        if (diferencia[i] > 0)
            printf("%+4d |\n", diferencia[i]); 
        else 
            printf("%4d |\n", diferencia[i]); 
    }
    imprimirSeparador();
}
