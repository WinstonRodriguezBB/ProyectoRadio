//PUEDES UTILIZAR ESTE PARA HACER CAMBIOS Y INTEGRAR LOS DEMAS SIN TOCAR EL ORIGINAL

#include <stdio.h>    
#include <stdlib.h>
#include <string.h>                 
#include <ctype.h>
#include <time.h>
                                       
//CONSTANTES
#define MAX_REGISTROS 100 //CANTIDAD ESTANDAR PARA REGISTRO
#define MAX_NOMBRE_CANCION 50  //LONGITUD DEL NOMBRE DE CANCION                                
#define MAX_NOMBRE_EMPRESA 30  //LONGITUD DEL NOMBRE DE  EMPRESA
#define MAX_NOMBRE_SHOW 100   //LONGITUD DEL NOMBRE DE SHOW
#define MAX_PROGRAMACION 500 //LONGITUD DEL NOMBRE PARA LA PROGRAMACION DE GRILLA 
#define SEGUNDOS_3_MIN 180 // 3 MINUTOS EQUIVALENTE A SEGUNDOS(PARA QUE LA PUBLICIDAD NO SE REPITA AL MENOS QUE TENGA 3 MINUTOS DE DIFERENCIA)
#define NO_USADA -20000  //tomamos en cuanta si ha sido usada (eficiente en el procedimeinto)

/*---------------------------------------------ESTRUCTURAS-------------------------------------------------------------------*/
    typedef struct {
        char nombre[MAX_NOMBRE_CANCION];
        int minutos;
        int segundos;
        int puntuacion;
    }canciones;

    typedef struct {
        char empresa[MAX_NOMBRE_EMPRESA];
        int segundos;
        int veces;
    }publicidad;

    typedef struct {
        char nombre[MAX_NOMBRE_SHOW];
        int minutos;
        int segundos;
        int segmentos;
        int preferencia;
    }shows;

    typedef struct {
        int hora;
        int minutos;
        int segundos;
        char tipo; // 'S', 'P' o 'C'
        char nombre[100]; // nombre
    }Programacion;


/*---------------------------------------------FUNCIONES----------------------------------------------------------------------*/
    void generar_grilla_dia(
    canciones registro_de_canciones[], int total_canciones,
    publicidad registro_de_publicidad[], int total_publicidad,
    shows registro_de_show[], int total_shows,
    FILE *salida,
    int dia
 );

/*-------------------------------------------INT MAIN----------------------------------------*/

    int main() {

        FILE *archivo_shows,
            *archivo_publicidad,
            *archivo_canciones; // ARCHIVOS DE ENTRADA
        FILE *grilla_lunes,
            *grilla_martes, 
            *grilla_miercoles,
            *grilla_jueves,
            *grilla_viernes,
            *grilla_sabado,
            *grilla_domingo; // ARCHIVOS DE SALIDA
        int i,largo; //VARIABLES UNIVERSALES(SE USARAN SIEMPRE) 
        char linea[100]; // LEER E CARGAR DATOS A LAS ESTRUCTURAS
       

        srand(time(NULL));
        Programacion programa_grilla[MAX_PROGRAMACION];

/*-------------------------------------CONFIRMA QUE LAS CANCIONES SE ABRIERON CON EXITO--------------------------------------------------------------------------*/
    if((archivo_canciones=fopen("canciones.in.txt","r"))==NULL){
        printf("error al abrir el archivo cancione.in\n");
        exit(1);
        }

    if((archivo_publicidad=fopen("publicidad.in","r"))==NULL){
        printf("error al abrir el archivo publicidad.in\n");
        exit(1);
        }

     if((archivo_shows=fopen("shows.in","r"))==NULL){
        printf("error al abrir el archivo shows.in\n");
        exit(1);
        }

     if((grilla_lunes=fopen("grilla_lunes.out","w"))==NULL){
        printf("error al abrir el grilla_lunes.out\n");
        exit(1);
        }

     if((grilla_martes=fopen("grilla_martes.out","w"))==NULL){
        printf("error al abrir el grilla_martes.out\n");
        exit(1);
        }

     if((grilla_miercoles=fopen("grilla_miercoles.out","w"))==NULL){
        printf("error al abrir el grilla_miercoles.out\n");
        exit(1);
        }

     if((grilla_jueves=fopen("grilla_jueves.out","w"))==NULL){
        printf("error al abrir el grilla_jueves.out\n");
        exit(1);
        }

     if((grilla_viernes=fopen("grilla_viernes.out","w"))==NULL){
        printf("error al abrir el grilla_viernes.out\n");
        exit(1);
        }

     if((grilla_sabado=fopen("grilla_sabado.out","w"))==NULL){
        printf("error al abrir el grilla_sabado.out\n");
        exit(1);
        }

     if((grilla_domingo=fopen("grilla_domingo.out","w"))==NULL){
        printf("error al abrir el grilla_domingo.out\n");
        exit(1);
        }

/*----------------------------------------------------------------GUARDAR DATOS EN REGISTROS_CANCIONES----------------------------------------------------------------------------------*/
    
    int total_canciones; //cantidad de canciones que va leer
    fscanf(archivo_canciones, "%d\n", &total_canciones);
    canciones registro_de_canciones[total_canciones]; //declaramos el registro y la cantidad que tendra

        for (i = 0; i < total_canciones; i++) { //leera y guardara los datos en el registro
        
            fgets(linea, sizeof(linea), archivo_canciones); //guardamos la linea tal cual esta
        
            sscanf(linea, "%49[a-zA-Z ] %d %d %d", //informamos que el nombre va a estar compuesto por letras tanto mayusculas como minusculas luego leera 3 numeros separados por espacios
                    registro_de_canciones[i].nombre, 
                    &registro_de_canciones[i].minutos, 
                    &registro_de_canciones[i].segundos, 
                    &registro_de_canciones[i].puntuacion);
        
            largo = strlen(registro_de_canciones[i].nombre); //eliminamos los espacios en blanco al final de la cadena
            while (largo > 0 && isspace(registro_de_canciones[i].nombre[largo - 1])) {
                    registro_de_canciones[i].nombre[largo - 1] = '\0';
                    largo--;
                }
        }

    fclose(archivo_canciones);

/*---------------------------------------------------------GUARDAR DATOS EN REGISTROS_PUBLICIDAD------------------------------------------------------------------------------*/
        
        int total_publicidad=0; // con ese contador sabremos cuanta publicidad hay en el archivo
        publicidad registro_de_publicidad[MAX_REGISTROS]; //declaramos el registro y la cantidad que tendra (en este caso usamos una cantidad estandar)

        while (fgets(linea, sizeof(linea), archivo_publicidad) != NULL && total_publicidad < MAX_REGISTROS) { //leeremos y copiaremos tal cual las lineas hasta el que no haya un problema en el archivo o el fin de este y mientras el contandor sea menor a la cantidad establecidad anteriormente

                sscanf(linea, "%29[^0-9] %d %d", //informamos que el nombre va a ser hasta que encuentre un numero, luego leera 3 numeros separados por espacios
                        registro_de_publicidad[total_publicidad].empresa, 
                        &registro_de_publicidad[total_publicidad].segundos, 
                        &registro_de_publicidad[total_publicidad].veces);
        
                largo = strlen(registro_de_publicidad[total_publicidad].empresa); //eliminamos los espacios en blanco al final de la cadena
                while (largo > 0 && isspace(registro_de_publicidad[total_publicidad].empresa[largo - 1])) {
                        registro_de_publicidad[total_publicidad].empresa[largo - 1] = '\0';
                        largo--;
                        }

                total_publicidad++; //sabremos cuantas veces hemos hecho este proeso
            } 

        fclose(archivo_publicidad);

/*---------------------------------------------------------GUARDAR DATOS EN REGISTRO_SHOW--------------------------------------------------------*/

        int total_shows; //cantidad de shows que va leer
        fscanf(archivo_shows, "%d\n", &total_shows);
        shows registro_de_show[total_shows]; //declaramos el registro y la cantidad que tendra

        for (i = 0; i < total_shows; i++) { //leera y guardara los datos en el registro
        
            fgets(linea, sizeof(linea), archivo_shows); //guardamos la linea tal cual esta
            
            sscanf(linea, "%99[a-zA-Z ] %d %d %d %d",  //informamos que el nombre va a estar compuesto por letras tanto mayusculas como minusculas luego leera 3 numeros separados por espacios
                    registro_de_show[i].nombre, 
                    &registro_de_show[i].minutos, 
                    &registro_de_show[i].segundos, 
                    &registro_de_show[i].segmentos,
                    &registro_de_show[i].preferencia);
                
            
            largo = strlen(registro_de_show[i].nombre); //eliminamos los espacios en blanco al final de la cadena
            while (largo > 0 && isspace(registro_de_show[i].nombre[largo - 1])) {
                    registro_de_show[i].nombre[largo - 1] = '\0';
                    largo--;
                    }
            }

        fclose(archivo_shows);

/*---------------------------------------------GENERAR GRILLA PARA TODA LA SEMANA-------------------------------------------------------------*/
    int d = 0;
    FILE *salida;
    for (int d = 0; d < 7; d++) {
            switch (d) {
                    case 0: salida = grilla_lunes; break;
                    case 1: salida = grilla_martes; break;
                    case 2: salida = grilla_miercoles; break;
                    case 3: salida = grilla_jueves; break;
                    case 4: salida = grilla_viernes; break;
                    case 5: salida = grilla_sabado; break;
                    case 6: salida = grilla_domingo; break;
                    }
            generar_grilla_dia(
                        registro_de_canciones, total_canciones,
                        registro_de_publicidad, total_publicidad,
                        registro_de_show, total_shows,
                        salida,
                        d
                    );
    }

/*---------------------------------------CIERRE DE ARCHIVOS DE SALIDA--------------------------------------------------------------*/
    //por los momentos se cierra asi(tal vez se tenga que cerra de otra forma)
    fclose(grilla_lunes);
    fclose(grilla_martes);
    fclose(grilla_miercoles);
    fclose(grilla_jueves);
    fclose(grilla_viernes);
    fclose(grilla_sabado);
    fclose(grilla_domingo);



printf("Se generaron grillas para los 7 dias.\n");

return 0;
}



/*--------------------------------------------------FUNCION GENERAR_GRILLA------------------------------------------------------------------------------------------*/
    void generar_grilla_dia(
                canciones registro_de_canciones[], int total_canciones,
                publicidad registro_de_publicidad[], int total_publicidad,
                shows registro_de_show[], int total_shows,
                FILE *salida,
                int dia
            ) {

                int i;
                int tiempo_actual = 0; // 00:00:00 se llevara la cuenta en segundos
                int hora, minutos, segundos;// h, m, spara poder imprimir lahora actual en el archivo

                // Arrays auxiliares para no modificar los originales(la mayoria almacena su tiempo en segundos)
                int ultimoUsoCancion[MAX_REGISTROS]; //toma el tiempo de la utlima vez que sono la cancion
                int vecesRestantesCanciones[MAX_REGISTROS]; //UNA CANTIDAD DE VECES QUE SE TIENE QUE REPRODUCIR LA CANCION (posiblemente no sea necesario)
                int ultimoUsoPublicidad[MAX_REGISTROS]; //almacena en segundos cuando la publicida fue usada por ultima vez
                int vecesPublicidad[MAX_REGISTROS]; //almacena cuantas veces la publicidad ha sido usada(para que cumpla con la cantidad de tiempo establecido)
                int segmentosRestantes[MAX_REGISTROS]; //almacena la cantidad de segmentos que faltan por emitir
                int showsUsados[MAX_REGISTROS]; //registra si el shows fue usado o completado

                // Inicializar canciones
                for (i = 0; i < total_canciones; i++) {
                    ultimoUsoCancion[i] = -14400; //el su ultimo uso son 4 horas para asegurar que cumple con la condicion
                    vecesRestantesCanciones[i] = registro_de_canciones[i].puntuacion;//se utiliza como la cantidad de veces que la cancion de ser emitada (posiblemente no sea necesario)
                }

                // Inicializar publicidad
                for (i = 0; i < total_publicidad; i++) {
                    ultimoUsoPublicidad[i] = NO_USADA; //tomar en cuenta si ha sido usado 
                    vecesPublicidad[i] = registro_de_publicidad[i].veces; //guardamos las veces que la publicidad sera usada
                }

                // Inicializar shows y segmentos
                for (i = 0; i < total_shows; i++) {
                        showsUsados[i] = 0; //iniciamos con que ningun show ha sido usado aun
                        if( registro_de_show[i].segmentos > 0 ){ //confirmamos que tenga la cantidad de segmento
                                segmentosRestantes[i] = registro_de_show[i].segmentos; //lo asignamos pra llevar la cuenta
                            }else{ //tomamos como medida de segurida en caso de que no tenga ninguna
                                segmentosRestantes[i] = 1;
                            } 
                }
                                            
                // Horarios estelares en segundos
                int horariosEstelares[3][2] = { //tiempo de horarios estelares en segundos (conversion)
                    {7*3600, 9*3600}, //07:00 a 09:00 = 25,200 a 32,400
                    {12*3600, 14*3600}, //12:00 a 14:00 = 43,200 a 50,400
                    {18*3600, 19*3600} //18:00 a 19:00 = 64,800 a 68,400
                };

                int turnoRelleno = 0; // 1 = despues de un segmento toca publicidad/cancion, eficiente para llevar el control

                while (tiempo_actual < 24*3600) { //este while es elprincipal que va a seguir hasta haber cumplido las 24 horas
                        hora = tiempo_actual / 3600;
                        minutos = (tiempo_actual % 3600) / 60;
                        segundos = tiempo_actual % 60;

                        int elementoInsertado = 0; //llevamos el control si se inserto un show, si lo hizo se repite el bucle y salta los demas
                                                    //sino, sale y va directo a rellenar con canciones y publicidad

 /*----------------------------------------------------Bloque de relleno: 2 publicidades + 1 canciones-------------------------------------------------------------------------------*/
                    if (turnoRelleno) {
                            /*---------------AGREGAMOS AL MENOS 3 PUBLICIDAD-----------------------*/
                                //Cpublicidad se inicia y recurrera 2 o maximo 3 veces para poder escoger 3 publicidades 
                                for (int Cpublicidad = 0;Cpublicidad < 2; Cpublicidad++) { //busca candidatos para rellenar el segmento
                                        int candidatosPublicidad[MAX_REGISTROS], // lista vacia para guardar los indice de las publicidades que cumple
                                        cantidadPublicidad = 0; //
                                        for (i = 0; i < total_publicidad; i++) {
                                                if (vecesPublicidad[i] > 0 && tiempo_actual - ultimoUsoPublicidad[i] >= SEGUNDOS_3_MIN) { //confirmamos que la cantidad de veces no sean cero y que tenga el espacion de 3 minutos
                                                        candidatosPublicidad[cantidadPublicidad++] = i; //guarda el indice del anuncio valido
                                                    }   
                                            }               

                                         if (cantidadPublicidad > 0) { // si encontramos al menos un candidato
                                                int indicePublicidad = candidatosPublicidad[rand() % cantidadPublicidad]; //selecionara aleatoriamente alguno de ellos
                                                fprintf(salida, "%02d %02d %02d P %s\n", //imprimimos en el archivo
                                                        hora, minutos, segundos, registro_de_publicidad[indicePublicidad].empresa);

                                                ultimoUsoPublicidad[indicePublicidad] = tiempo_actual; //actualizamos su uso
                                                vecesPublicidad[indicePublicidad]--; //actualizamos las veces que fue usada
                                                tiempo_actual += registro_de_publicidad[indicePublicidad].segundos + 1; //avanza el tiempo
                                            } else {
                                                 break; //si no hay candidatos rompemos el bucle (medida de seguridad)
                                                }
                                    }

                               /*--------AGREGAMOS 2 CANCIONES-----------*/
                                //Ccanciones se inicia y recurrera 2  para poder escoger las canciones
                                for (int Ccanciones = 0; Ccanciones < 1; Ccanciones++) {
                                        int candidatosCancion[MAX_REGISTROS], // // lista vacia para guardar los indice de las canciones que cumple
                                        cantCanciones = 0; //
                                        for (i = 0; i < total_canciones; i++) {
                                                if ((tiempo_actual - ultimoUsoCancion[i] >= 14400) && (vecesRestantesCanciones[i] > 0)) { //confirmamos si cumple con los requisitos
                                                        candidatosCancion[cantCanciones++] = i;//guarda el indice si es valida
                                                    }
                                            }       

                                            if (cantCanciones > 0) { // si encontramos al menos un candidato
                                                    int indiceCancion = candidatosCancion[rand() % cantCanciones];//escogemos alguna de ellas aleatoriamente
                                                    fprintf(salida, "%02d %02d %02d C %s\n",
                                                            hora, minutos, segundos, registro_de_canciones[indiceCancion].nombre);

                                                    ultimoUsoCancion[indiceCancion] = tiempo_actual; //actualizamos su uso
                                                    vecesRestantesCanciones[indiceCancion]--; //actualizamos las veces que fue usada
                                                    tiempo_actual += registro_de_canciones[indiceCancion].minutos*60 + registro_de_canciones[indiceCancion].segundos + 1; //avanza el tiempo
                                                } else {
                                                    break; //si no hay candidatos rompemos el bucle (medida de seguridad)
                                                    }
                                        }       

                                turnoRelleno = 0; 
                                continue;
                    }      

 /*--------------------------------------------------SHOWS (SEGMENTOS)------------------------------------------------------------------------------*/
                    
                    for (i = 0; i < total_shows; i++) {
                            if (!showsUsados[i] && segmentosRestantes[i] > 0) { //si se cumple que al show le quede segmentos por emitir
                                // Verificar si es horario estelar
                                        int esEstelar = 0; //lo iniciamos en falso
                                        if (registro_de_show[i].preferencia >= 8) { // escogeres los de mayor preferencia
                                                for (int indiceHorario = 0; indiceHorario < 3; indiceHorario++) {
                                                        if (tiempo_actual >= horariosEstelares[indiceHorario][0] && tiempo_actual < horariosEstelares[indiceHorario][1]) { //verifica si esta dentro de algun horario estelar
                                                                esEstelar = 1; //se convierte en verdadero
                                                                break; //salimos del bucle interno de horarios (ya encontramos uno)
                                                            }  
                                                    }
                                            } else {
                                                esEstelar = 1; // no estelares entran siempre (baja prefernecia)
                                                }

                                        if (esEstelar) {
                                                //calculo de duracion
                                                int duracionTotal = registro_de_show[i].minutos*60 + registro_de_show[i].segundos;
                                                int cantSegmentos;
                                                if (registro_de_show[i].segmentos > 0) {
                                                    cantSegmentos = registro_de_show[i].segmentos;
                                                    } else {
                                                        cantSegmentos = 1; 
                                                        }
                                                                    
                                                int duracionSegmento = duracionTotal / cantSegmentos;

                                                fprintf(salida, "%02d %02d %02d S %s\n",
                                                        hora, minutos, segundos, registro_de_show[i].nombre);

                                                tiempo_actual += duracionSegmento; 
                                                segmentosRestantes[i]--; //restamos la cantidad de segmentos

                                                if (segmentosRestantes[i] == 0) {
                                                        showsUsados[i] = 1;
                                                    }

                                                turnoRelleno = 1; // despues de este segmento toca relleno
                                                elementoInsertado = 1;
                                                break;
                                            }      
                            }
                        }

                        if (elementoInsertado) continue;

 /*----------------------------------------PUBLICIDAD NORMAL (SI NO HAY SHOWS)----------------------------------------------------------------------------*/

                    int candidatosPublicidad2[MAX_REGISTROS], cantPublicidad2 = 0; //tener la cantidad de publicidad
                    for (i = 0; i < total_publicidad; i++) {
                            if (vecesPublicidad[i] > 0 && tiempo_actual - ultimoUsoPublicidad[i] >= SEGUNDOS_3_MIN) {//si el anuncio tienes todavias repeticiones asignadas y 3 minutos de diferecia de su ultimas vez es candidato
                                candidatosPublicidad2[cantPublicidad2++] = i;
                            }
                        }

                    if (cantPublicidad2 > 0) {
                            int idxPublicidad = candidatosPublicidad2[rand() % cantPublicidad2];//escoge de alli la publicidad de forma aleatoria
                            fprintf(salida, "%02d %02d %02d P %s\n",
                                    hora, minutos, segundos, registro_de_publicidad[idxPublicidad].empresa);

                            ultimoUsoPublicidad[idxPublicidad] = tiempo_actual;//guardamos su ultima vez
                            vecesPublicidad[idxPublicidad]--;//disminuimos la veces que se debe repetir
                            tiempo_actual += registro_de_publicidad[idxPublicidad].segundos + 1;//actualizamos el tiempo
                            continue;
                        }

 /*------------------------------------------------CANCIONES NORMALES (SIN SHOWS)------------------------------------------------------------------------------------------------*/
                    int candidatosCancion2[MAX_REGISTROS], cantCanciones2 = 0;//tener la cantidad de canciones que cumpli con los requisitos
                    for (i = 0; i < total_canciones; i++) {
                            if ((tiempo_actual - ultimoUsoCancion[i] >= 14400) && (vecesRestantesCanciones[i] > 0)) {//si cumple con las condiciones
                                    candidatosCancion2[cantCanciones2++] = i;
                                }
                        }

                    if (cantCanciones2 > 0) {
                            int indiceCancion = candidatosCancion2[rand() % cantCanciones2];//escogemos la cancion de forma aleatoria
                            fprintf(salida, "%02d %02d %02d C %s\n",
                                        hora, minutos, segundos, registro_de_canciones[indiceCancion].nombre);

                            ultimoUsoCancion[indiceCancion] = tiempo_actual;//guardamos la ultima vez que se emitio
                            vecesRestantesCanciones[indiceCancion]--;
                            tiempo_actual += registro_de_canciones[indiceCancion].minutos*60 + registro_de_canciones[indiceCancion].segundos + 1;//actualizamos el tiempo
                            continue;
                        }

 /*--------------------------------AVANZAR SI NO HAY NADA----------------------------------*/
                        tiempo_actual += 1;
                    }
    }
