#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_USUARIOS 8
#define MAX_LEN 9  // 8 caracteres + 1 para el '\0'

// Estructura para almacenar usuario y contraseña
typedef struct {
    char usuario[MAX_LEN];
    char contrasena[MAX_LEN];
} Usuario;

// Prototipos de funciones de autenticación
int cargarUsuarios(Usuario usuarios[], int *total);
int guardarUsuarios(Usuario usuarios[], int total);
int registrarUsuario(Usuario usuarios[], int *total);
int iniciarSesion(Usuario usuarios[], int total);
void mostrarMenuPrincipal();
int eliminarUsuario(Usuario usuarios[], int *total);
int validarLongitud(char *texto, int maxLen);
int validarSoloLetras(char *texto);
int validarSoloNumeros(char *texto);

// Prototipos de tus funciones existentes
void merge(int arr[], int l, int m, int r);
void mergeSort(int arr[], int l, int r);
void numeroaleatorio();
void linea_horizontal();
void linea_horizontal2();
void fila(char tipo[], char bytes[], char restriccion[], char rango[], char acepta[]);
void fila2(char tipos[], char bytes2[], char restricciones2[], char uso[]);

// Función para validar longitud de texto
int validarLongitud(char *texto, int maxLen) {
    int len = strlen(texto);
    if (len == 0) {
        printf("| Error: El campo no puede estar vacio.                                  |\n");
        return 0;
    }
    if (len > maxLen) {
        printf("| Error: El texto excede los %d caracteres permitidos.                     |\n", maxLen);
        printf("| Tiene %d caracteres. Por favor, reduzca la longitud.                    |\n", len);
        return 0;
    }
    return 1;
}

// Función para validar que solo tenga letras
int validarSoloLetras(char *texto) {
    for(int i = 0; i < strlen(texto); i++) {
        if(!isalpha(texto[i])) {
            printf("| Error: El nombre de usuario solo debe contener letras.                 |\n");
            return 0;
        }
    }
    return 1;
}

// Función para validar que solo tenga números
int validarSoloNumeros(char *texto) {
    for(int i = 0; i < strlen(texto); i++) {
        if(!isdigit(texto[i])) {
            printf("| Error: Solo se permiten numeros.                                      |\n");
            return 0;
        }
    }
    return 1;
}

// Función para limpiar el buffer de entrada
void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Función para cargar usuarios desde archivo
int cargarUsuarios(Usuario usuarios[], int *total) {
    FILE *archivoUsuarios = fopen("usuarios.txt", "r");
    FILE *archivoPass = fopen("contrasenas.txt", "r");

    *total = 0;

    if (archivoUsuarios == NULL || archivoPass == NULL) {
        if (archivoUsuarios) fclose(archivoUsuarios);
        if (archivoPass) fclose(archivoPass);
        return 1;
    }

    while (*total < MAX_USUARIOS &&
           fgets(usuarios[*total].usuario, MAX_LEN, archivoUsuarios) != NULL &&
           fgets(usuarios[*total].contrasena, MAX_LEN, archivoPass) != NULL) {

        usuarios[*total].usuario[strcspn(usuarios[*total].usuario, "\n")] = 0;
        usuarios[*total].contrasena[strcspn(usuarios[*total].contrasena, "\n")] = 0;
        (*total)++;
    }

    fclose(archivoUsuarios);
    fclose(archivoPass);
    return 1;
}

// Función para guardar usuarios en archivo
int guardarUsuarios(Usuario usuarios[], int total) {
    FILE *archivoUsuarios = fopen("usuarios.txt", "w");
    FILE *archivoPass = fopen("contrasenas.txt", "w");

    if (archivoUsuarios == NULL || archivoPass == NULL) {
        if (archivoUsuarios) fclose(archivoUsuarios);
        if (archivoPass) fclose(archivoPass);
        return 0;
    }

    for (int i = 0; i < total; i++) {
        fprintf(archivoUsuarios, "%s\n", usuarios[i].usuario);
        fprintf(archivoPass, "%s\n", usuarios[i].contrasena);
    }

    fclose(archivoUsuarios);
    fclose(archivoPass);
    return 1;
}

// Función para registrar un nuevo usuario
int registrarUsuario(Usuario usuarios[], int *total) {
    if (*total >= MAX_USUARIOS) {
        printf("\n|----------------------------------------------------------------------|\n");
        printf("| Error: Se ha alcanzado el limite maximo de %d usuarios.              |\n", MAX_USUARIOS);
        printf("| No se pueden registrar mas usuarios.                                 |\n");
        printf("|----------------------------------------------------------------------|\n");
        return 0;
    }

    Usuario nuevo;
    printf("\n|------------------- REGISTRO DE NUEVO USUARIO --------------------|\n");
    printf("| Usuarios actuales: %d/%d                                            |\n", *total, MAX_USUARIOS);
    printf("| NOTA: Usuario (solo letras) y contrasena (solo numeros)             |\n");
    printf("|       Maximo 8 caracteres cada uno                                  |\n");
    printf("|---------------------------------------------------------------------|\n");

    do {
        printf("| Ingrese nombre de usuario (solo letras, max 8): ");
        scanf("%s", nuevo.usuario);
        if (!validarLongitud(nuevo.usuario, 8)) {
            continue;
        }
        if (!validarSoloLetras(nuevo.usuario)) {
            continue;
        }
        break;
    } while(1);

    // Verificar si el usuario ya existe
    for (int i = 0; i < *total; i++) {
        if (strcmp(usuarios[i].usuario, nuevo.usuario) == 0) {
            printf("| Error: El usuario '%s' ya existe.                               |\n", nuevo.usuario);
            return 0;
        }
    }

    do {
        printf("| Ingrese contrasena (solo numeros, max 8): ");
        scanf("%s", nuevo.contrasena);
        if (!validarLongitud(nuevo.contrasena, 8)) {
            continue;
        }
        if (!validarSoloNumeros(nuevo.contrasena)) {
            continue;
        }
        break;
    } while(1);

    usuarios[*total] = nuevo;
    (*total)++;

    if (guardarUsuarios(usuarios, *total)) {
        printf("\n| Usuario registrado exitosamente!                                 |\n");
        printf("| Usuarios restantes: %d/%d                                          |\n", MAX_USUARIOS - (*total), MAX_USUARIOS);
        printf("|---------------------------------------------------------------------|\n");
        return 1;
    } else {
        printf("| Error al guardar el usuario.                                      |\n");
        (*total)--;
        return 0;
    }
}

// Función para eliminar usuario
int eliminarUsuario(Usuario usuarios[], int *total) {
    if (*total == 0) {
        printf("\n| No hay usuarios registrados para eliminar.                        |\n");
        return 0;
    }

    char usuarioAEliminar[MAX_LEN];
    printf("\n|--------------------- ELIMINAR USUARIO ------------------------|\n");
    printf("| Usuarios registrados actualmente: %d/%d                            |\n", *total, MAX_USUARIOS);
    printf("|---------------------------------------------------------------------|\n");

    printf("\n| Lista de usuarios:                                                  |\n");
    for (int i = 0; i < *total; i++) {
        printf("| %d. %s                                                          |\n", i+1, usuarios[i].usuario);
    }

    printf("\n| Ingrese el nombre de usuario a eliminar: ");
    scanf("%s", usuarioAEliminar);

    int posicion = -1;
    for (int i = 0; i < *total; i++) {
        if (strcmp(usuarios[i].usuario, usuarioAEliminar) == 0) {
            posicion = i;
            break;
        }
    }

    if (posicion == -1) {
        printf("| Error: El usuario '%s' no existe.                                 |\n", usuarioAEliminar);
        return 0;
    }

    // Confirmar eliminación
    char confirmacion;
    printf("| Esta seguro que desea eliminar al usuario '%s'? (s/n): ", usuarioAEliminar);
    scanf(" %c", &confirmacion);

    if (confirmacion != 's' && confirmacion != 'S') {
        printf("| Eliminacion cancelada.                                             |\n");
        return 0;
    }

    // Desplazar los usuarios restantes
    for (int i = posicion; i < *total - 1; i++) {
        strcpy(usuarios[i].usuario, usuarios[i+1].usuario);
        strcpy(usuarios[i].contrasena, usuarios[i+1].contrasena);
    }
    (*total)--;

    if (guardarUsuarios(usuarios, *total)) {
        printf("| Usuario eliminado exitosamente!                                   |\n");
        printf("| Usuarios restantes: %d/%d                                          |\n", *total, MAX_USUARIOS);
        printf("|---------------------------------------------------------------------|\n");
        return 1;
    } else {
        printf("| Error al guardar los cambios.                                     |\n");
        return 0;
    }
}

// Función para iniciar sesión
int iniciarSesion(Usuario usuarios[], int total) {
    char user[MAX_LEN], pass[MAX_LEN];
    int intentos = 3;

    printf("\n|--------------------- INICIO DE SESION ------------------------|\n");
    printf("| NOTA: Usuario (solo letras) y contrasena (solo numeros)        |\n");
    printf("|-----------------------------------------------------------------|\n");

    while (intentos > 0) {
        printf("| Usuario: ");
        scanf("%s", user);

        if (!validarLongitud(user, 8) || !validarSoloLetras(user)) {
            intentos--;
            if (intentos > 0) {
                printf("| Intentos restantes: %d                                           |\n", intentos);
            }
            continue;
        }

        printf("| Contrasena: ");
        scanf("%s", pass);

        if (!validarLongitud(pass, 8) || !validarSoloNumeros(pass)) {
            intentos--;
            if (intentos > 0) {
                printf("| Intentos restantes: %d                                           |\n", intentos);
            }
            continue;
        }

        for (int i = 0; i < total; i++) {
            if (strcmp(usuarios[i].usuario, user) == 0 &&
                strcmp(usuarios[i].contrasena, pass) == 0) {
                printf("\n| Bienvenido, %s!                                               |\n", user);
                printf("|-----------------------------------------------------------------|\n");
                return 1;
            }
        }

        intentos--;
        if (intentos > 0) {
            printf("| Usuario o contrasena incorrectos. Intentos restantes: %d           |\n", intentos);
            printf("|-----------------------------------------------------------------|\n");
        }
    }

    printf("| Demasiados intentos fallidos. Saliendo del programa...          |\n");
    printf("|-----------------------------------------------------------------|\n");
    return 0;
}

// Función para mostrar el menú principal de autenticación
void mostrarMenuPrincipal() {
    printf("\n|------------------ SISTEMA DE AUTENTICACION -------------------|\n");
    printf("|  1. Iniciar Sesion                                            |\n");
    printf("|  2. Registrar Nuevo Usuario                                   |\n");
    printf("|  3. Eliminar Usuario                                          |\n");
    printf("|  4. Salir                                                     |\n");
    printf("|---------------------------------------------------------------|\n");
    printf("| Seleccione una opcion: ");
}

// Tus funciones existentes
void merge(int arr[], int l, int m, int r) {
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;

    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));

    for (i = 0; i < n1; i++) L[i] = arr[l + i];
    for (j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    i = 0; j = 0; k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    free(L);
    free(R);
}

void mergeSort(int arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

// Función para validar entrada de números enteros
int validarEntradaEntero(char *texto) {
    for(int i = 0; i < strlen(texto); i++) {
        if(!isdigit(texto[i])) {
            return 0;
        }
    }
    return 1;
}

void numeroaleatorio()
{
    float numero=0, numerorandomul=0, numerorandomdiv=0, numerorandomsum=0, numerorandomres=0, arre[6], temp;
    int i=0, j=0;
    char entrada[100];

    printf("\n|------------------- NUMERO ALEATORIO -------------------------|\n");

    for(i=0; i < 7; i++)
    {
        do {
            printf("| Proporcione un numero (solo numeros): ");
            scanf("%s", entrada);
            if(validarEntradaEntero(entrada)) {
                numero = atof(entrada);
                break;
            } else {
                printf("| Error: Solo se permiten numeros.                                |\n");
            }
        } while(1);

       srand(time(NULL));

       numerorandomul= rand()%11;
       numerorandomdiv= rand()%11;
       numerorandomsum= rand()%11;
       numerorandomres= rand()%11;

       if (numerorandomdiv <= 0)
       {
           numerorandomdiv= rand()%11;
       }

       numero= numero * numerorandomul;
       numero= numero / numerorandomdiv;
       numero= numero + numerorandomsum;
       numero= numero - numerorandomres;

       arre[i]=numero;

       for(j=0; j < 7 ; j++)
       {
           if(arre[i] > 0)
           {
                if(arre[i] == arre[j])
               {
                   arre[i]= numero + 1;
               }
           }
       }

        printf("| El numero en posicion %i es: %.2f                            |\n", i, arre[i]);
    }

    printf("|-----------------------------------------------------------------|\n");
    printf("| Arreglo:                                                        |\n");
    printf("| ");
    for(i=0; i < 7; i++)
    {
        printf("%.2f ", arre[i]);
    }
    printf("                     |\n");

    for(i=0; i < 6; i++)
    {
        for(j=0; j < 6; j++)
        {
            if(arre[j+1] < arre[j])
            {
                temp= arre[j];
                arre[j]=arre[j+1];
                arre[j+1]=temp;
            }
        }
    }

    printf("| Arreglo ordenado:                                               |\n");
    printf("| ");
    for(i=0; i < 7; i++)
    {
        printf("%.2f ", arre[i]);
    }
    printf("                     |\n");
    printf("|-----------------------------------------------------------------|\n");
}

void linea_horizontal()
{
    printf("+----------------------+------------+----------------------------------------------------+--------------------------------+------------------------------------------+\n");
}

void linea_horizontal2()
{
    printf("+----------------------+------------+----------------------------------------------------+--------------------------------+\n");
}

void fila(char tipo[], char bytes[], char restriccion[], char rango[], char acepta[])
{
    printf("| %-20s | %-10s | %-50s | %-30s | %-40s |\n",
           tipo, bytes, restriccion, rango, acepta);
}

void fila2(char tipos[], char bytes2[], char restricciones2[], char uso[])
{
    printf("| %-20s | %-10s | %-50s | %-30s |\n",
           tipos, bytes2, restricciones2, uso);
}

int main() {
    Usuario usuarios[MAX_USUARIOS];
    int totalUsuarios = 0;
    int autenticado = 0;
    int opcionMenuPrincipal;
    char entradaOpcion[10];

    // Cargar usuarios existentes
    cargarUsuarios(usuarios, &totalUsuarios);

    printf("\n|------------------ SISTEMA DE GESTION DE USUARIOS ------------------|\n");
    printf("| NOTA: Usuario (solo letras) y contrasena (solo numeros)            |\n");
    printf("|       Maximo 8 caracteres cada uno                                 |\n");
    printf("| Usuarios registrados actualmente: %d/%d                                |\n", totalUsuarios, MAX_USUARIOS);
    printf("|------------------------------------------------------------------------|\n");

    // Menú de autenticación
    while (!autenticado) {
        mostrarMenuPrincipal();
        scanf("%s", entradaOpcion);

        // Validar que la opción sea un número
        if(!validarEntradaEntero(entradaOpcion)) {
            printf("| Error: Debe ingresar un numero (1-4).                              |\n");
            continue;
        }

        opcionMenuPrincipal = atoi(entradaOpcion);

        switch(opcionMenuPrincipal) {
            case 1:
                if (totalUsuarios == 0) {
                    printf("\n| No hay usuarios registrados. Debe registrar al menos un usuario.   |\n");
                } else {
                    autenticado = iniciarSesion(usuarios, totalUsuarios);
                }
                break;
            case 2:
                registrarUsuario(usuarios, &totalUsuarios);
                break;
            case 3:
                eliminarUsuario(usuarios, &totalUsuarios);
                break;
            case 4:
                printf("\n| Saliendo del programa...                                          |\n");
                printf("|------------------------------------------------------------------------|\n");
                return 0;
            default:
                printf("| Opcion invalida. Intente de nuevo (1-4).                            |\n");
        }
    }

    // Si llegamos aquí, el usuario está autenticado
    printf("\n");
    printf("|------------------------------------------------------------------------|\n");
    printf("|              ACCESO CONCEDIDO - BIENVENIDO AL PROGRAMA PRINCIPAL        |\n");
    printf("|------------------------------------------------------------------------|\n");

    // Tu código original del menú principal
    int opcion = 0, numero[52], simbolo[52];
    float arreglo[4], temp;
    int i = 0, j = 0, r = 0;

    do {
        printf("\n");
        printf("|------------------------- MENU PRINCIPAL --------------------------|\n");
        printf("|  1. Informacion de los tipos de datos de C (burbuja)              |\n");
        printf("|  2. Acomodar 5 numeros de manera ascendente                       |\n");
        printf("|  3. Parte 1 de acomodo de las cartas (solo las 6)                 |\n");
        printf("|  4. Parte 2 de acomodo de baraja (todo el mazo)                   |\n");
        printf("|  5. Burbuja mejorado                                              |\n");
        printf("|  6. Merge sort                                                    |\n");
        printf("|  7. Numero aleatorio                                              |\n");
        printf("|  8. Registrar nuevo usuario (max %d)                              |\n", MAX_USUARIOS);
        printf("|  9. Eliminar usuario                                              |\n");
        printf("| 10. Salir                                                         |\n");
        printf("|-------------------------------------------------------------------|\n");
        printf("| Seleccione una opcion (1-10): ");
        scanf("%s", entradaOpcion);

        // Validar que la opción sea un número
        if(!validarEntradaEntero(entradaOpcion)) {
            printf("| Error: Debe ingresar un numero (1-10).                               |\n");
            continue;
        }

        opcion = atoi(entradaOpcion);
        printf("\n");

        switch(opcion) {
            case 1:
                printf("| Que es tipo de dato?                                              |\n");
                printf("| Los tipos de datos definen el conjunto de valores que puede      |\n");
                printf("| tomar una variable, la memoria que ocupa y las operaciones que   |\n");
                printf("| se pueden realizar.                                              |\n");
                printf("|-------------------------------------------------------------------|\n\n");

                linea_horizontal();
                fila("Tipo", "Bytes", "Restriccion", "Rango                         ", "tipo que acepta");
                linea_horizontal();

                fila("char", "1", "Puede cambiar si es signed o unsigned", "-128 a 127 o 0 a 255", "caracteres o numeros enteros pequenos");
                fila(" ", " ", "Muy poco rango  "," "," ");
                fila(" ", " ", "Facil provocar errores al guardar numeros grandes", " ", " ");
                linea_horizontal();
                fila("signed char", "1", "Rango muy pequeno","-128 a 127", "numeros enteros positivos y negativos");
                fila(" "," ","se desborda rapido"," "," ");
                linea_horizontal();
                fila("unsigned char", "1", "No acepta negativos", "0 a 255", "numero enteros positivos");
                fila(" "," ","errores al hacer restas"," ", " ");
                linea_horizontal();
                fila("short","2","Rango limitado","-32,768 a 32,767", "numeros enteros pequenos");
                fila(" ", " ", "overflow frecuente", " ", " ");
                linea_horizontal();
                fila("unsigned short", "2", "No permite negativos", "0 a 65,535", "numeros enteros sin signos");
                fila(" ", " ", "facil equivocarse", " ", " ");
                linea_horizontal();
                fila("int", "4", "Tiene limite", "-2,147,483,648 a 2,147,483,647", "numeros enteros");
                fila(" ", " ", "overflow sin aviso", " "," ");
                linea_horizontal();
                fila("unsigned int","4","No acepta negativos","0 a 4,294,967,295","numeros enteros solo positivos");
                fila(" ", " ", "errores logicos", " ", " ");
                linea_horizontal();
                fila("long","4 a 8","Tamano depende del sistema","-2147483648 a 2147483648", "numeros enteros grandes");
                fila(" "," ","mas memoria"," ", " ");
                linea_horizontal();
                fila("unsigned long","4 a 8","Sin negativos","0 a 4294967295", "numeros enteros grandes sin signos");
                fila(" "," ","dependencia del sistema"," ", " ");
                linea_horizontal();
                fila("long long","8","Usa mas memoria","-9.22*10^(-18) a 9.22*10^(18)", "numeros enteros muy grandes");
                fila(" "," ","no siempre necesario"," ", " ");
                linea_horizontal();
                fila("float", "4","Poca precision","3.4*10^(-38) a 3.4*10^(38)", "solo numeros decimales");
                fila(" "," ","errores en calculos"," ", " ");
                linea_horizontal();
                fila("double", "8", "Usa mas memoria","1.7*10^(-308) a 1.7*10^(308)", "numeros decimales con mayor presicion");
                fila(" "," ","sigue siendo inexacto"," ", " ");
                linea_horizontal();
                fila("long double","8 a 16","Consume mucha memoria","1.7*10^(-4932) a 1.7*10^(4932)", "numeros decimales de muy alta presicion");
                fila(" "," ","no es estandar"," ", " ");
                linea_horizontal();

                printf("\n| Existen otros tipos de datos los cuales son:                      |\n\n");

                linea_horizontal2();
                fila2("Tipo", "Bytes", "Restricciones", "Uso");
                linea_horizontal2();

                fila2("bool", "1", "Muy limitado", "Verdadero/Falso");
                fila2(" "," ","no sirve para calculos"," ");
                linea_horizontal2();
                fila2("void", "0", "No almacena datos", "Sin tipo");
                fila2(" "," ","no permite variables"," ");
                linea_horizontal2();
                fila2("enum","4","Depende de int","constante");
                fila2(" "," ","poco flexible"," ");
                linea_horizontal2();
                break;

            case 2:
                {
                    char entradaNum[100];
                    printf("|------------------ ACOMODAR 5 NUMEROS -----------------------|\n");
                    for(i=0; i < 5; i++)
                    {
                        do {
                            printf("| Ingrese el numero %d (solo numeros): ", i+1);
                            scanf("%s", entradaNum);
                            if(validarEntradaEntero(entradaNum)) {
                                arreglo[i] = atof(entradaNum);
                                break;
                            } else {
                                printf("| Error: Solo se permiten numeros.                                |\n");
                            }
                        } while(1);
                    }

                    printf("| Arreglo original:                                            |\n");
                    printf("| ");
                    for(i=0; i < 5; i++)
                    {
                        printf("%.2f ", arreglo[i]);
                    }
                    printf("                         |\n");

                    for(i=0; i < 4; i++)
                    {
                        for(j=0; j < 4; j++)
                        {
                            if(arreglo[j+1] < arreglo[j])
                            {
                                temp=arreglo[j];
                                arreglo[j]=arreglo[j+1];
                                arreglo[j+1]=temp;
                            }
                        }
                    }

                    printf("| Arreglo ordenado:                                             |\n");
                    printf("| ");
                    for(i=0; i < 5; i++)
                    {
                        printf("%.2f ", arreglo[i]);
                    }
                    printf("                         |\n");
                    printf("|-------------------------------------------------------------------|\n");
                }
                break;

            case 3:
                {
                    float arreglo_local[3], temp_local=0;
                    int i_local, j_local, opcion_local=0, arreglo2[3];
                    char entradaOpcionLocal[10];

                    printf("|------------------ ACOMODO DE CARTAS (PARTE 1) ----------------|\n");

                    for(i_local=0; i_local < 4; i_local++)
                    {
                        do {
                            printf("| Seleccione el simbolo de la carta %d (solo tarjetas 6):       |\n", i_local+1);
                            printf("| 1-pica   2-trebol   3-corazon   4-diamante                     |\n");
                            printf("| Opcion: ");
                            scanf("%s", entradaOpcionLocal);

                            if(!validarEntradaEntero(entradaOpcionLocal)) {
                                printf("| Error: Debe ingresar un numero (1-4).                            |\n");
                                continue;
                            }

                            opcion_local = atoi(entradaOpcionLocal);

                            if(opcion_local >= 1 && opcion_local <= 4) {
                                arreglo2[i_local] = opcion_local;
                                break;
                            } else {
                                printf("| Error: Opcion invalida (1-4).                                      |\n");
                            }
                        } while(1);
                    }

                    for(i_local=0; i_local < 4; i_local++)
                    {
                        for(j_local=0; j_local < 4; j_local++)
                        {
                            if(arreglo2[j_local + 1] > arreglo2[j_local])
                            {
                                temp_local = arreglo2[j_local];
                                arreglo2[j_local] = arreglo2[j_local + 1];
                                arreglo2[j_local + 1] = temp_local;
                            }
                        }
                    }

                    printf("| Su acomodo seria el siguiente:                                 |\n");
                    for(i_local=0; i_local < 4; i_local++)
                    {
                        printf("| 6 ");
                        if(arreglo2[i_local] == 1)
                        {
                            printf("diamante                                                  |\n");
                        }
                        if(arreglo2[i_local] == 2)
                        {
                            printf("corazon                                                   |\n");
                        }
                        if(arreglo2[i_local] == 3)
                        {
                            printf("trebol                                                    |\n");
                        }
                        if(arreglo2[i_local] == 4)
                        {
                            printf("pica                                                      |\n");
                        }
                    }
                    printf("|-------------------------------------------------------------------|\n");
                }
                break;

            case 4:
                srand(time(NULL));

                j = 0;
                for(i = 1; i <= 4; i++)
                {
                    for(int k = 1; k <= 13; k++)
                    {
                        numero[j] = k;
                        simbolo[j] = i;
                        j++;
                    }
                }

                for(i=0; i < 52; i++)
                {
                    r = rand()%52;
                    temp = numero[i];
                    numero[i] = numero[r];
                    numero[r] = temp;
                    temp = simbolo[i];
                    simbolo[i] = simbolo[r];
                    simbolo[r] = temp;
                }

                printf("|------------------ BARAJAR Y ORDENAR CARTAS -------------------|\n");
                printf("| ANTES DE ACOMODAR LAS CARTAS:                                 |\n");
                printf("|-------------------------------------------------------------------|\n");

                for(i=0; i < 52; i++)
                {
                    printf("| ");
                    if(numero[i] < 11 && numero[i] > 1)
                    {
                        printf("Carta %3d: %2d de ", i+1, numero[i]);
                    }
                    if(numero[i] == 11)
                    {
                        printf("Carta %3d: Jack de ", i+1);
                    }
                    if(numero[i] == 12)
                    {
                        printf("Carta %3d: Queen de ", i+1);
                    }
                    if(numero[i] == 13)
                    {
                        printf("Carta %3d: King de ", i+1);
                    }
                    if(numero[i] == 1)
                    {
                        printf("Carta %3d: As de ", i+1);
                    }

                    if(simbolo[i]==1)
                    {
                        printf("pica");
                    }
                    if(simbolo[i]==2)
                    {
                        printf("trebol");
                    }
                    if(simbolo[i]==3)
                    {
                        printf("corazon");
                    }
                    if(simbolo[i]==4)
                    {
                        printf("diamante");
                    }
                    printf(" |\n");
                }

                for(i=0; i < 51; i++)
                {
                    for(j=0; j < 51; j++)
                    {
                        if(numero[j+1] < numero[j])
                        {
                            temp = numero[j];
                            numero[j] = numero[j+1];
                            numero[j+1] = temp;
                            temp = simbolo[j];
                            simbolo[j] = simbolo[j+1];
                            simbolo[j+1] = temp;
                        }
                        if(numero[j+1] == numero[j])
                        {
                            if(simbolo[j+1]< simbolo[j])
                            {
                                temp = simbolo[j];
                                simbolo[j] = simbolo[j+1];
                                simbolo[j+1] = temp;
                            }
                        }
                    }
                }

                printf("|-------------------------------------------------------------------|\n");
                printf("| DESPUES DE ACOMODAR LAS CARTAS:                                  |\n");
                printf("|-------------------------------------------------------------------|\n");

                for(i=0; i < 52; i++)
                {
                    printf("| ");
                    if(numero[i] < 11 && numero[i] > 1)
                    {
                        printf("Carta %3d: %2d de ", i+1, numero[i]);
                    }
                    if(numero[i] == 11)
                    {
                        printf("Carta %3d: Jack de ", i+1);
                    }
                    if(numero[i] == 12)
                    {
                        printf("Carta %3d: Queen de ", i+1);
                    }
                    if(numero[i] == 13)
                    {
                        printf("Carta %3d: King de ", i+1);
                    }
                    if(numero[i] == 1)
                    {
                        printf("Carta %3d: As de ", i+1);
                    }

                    if(simbolo[i]==1)
                    {
                        printf("pica");
                    }
                    if(simbolo[i]==2)
                    {
                        printf("trebol");
                    }
                    if(simbolo[i]==3)
                    {
                        printf("corazon");
                    }
                    if(simbolo[i]==4)
                    {
                        printf("diamante");
                    }
                    printf(" |\n");
                }
                printf("|-------------------------------------------------------------------|\n");
                break;

            case 5:
                {
                    int arr[5];
                    int n = 5;
                    int intercambio;
                    char entradaNum[100];

                    printf("|------------------ BURBUJA MEJORADO ------------------------|\n");
                    printf("| Ingresa 5 numeros (solo numeros enteros):                  |\n");

                    for(i = 0; i < n; i++)
                    {
                        do {
                            printf("| Numero %d: ", i+1);
                            scanf("%s", entradaNum);
                            if(validarEntradaEntero(entradaNum)) {
                                arr[i] = atoi(entradaNum);
                                break;
                            } else {
                                printf("| Error: Solo se permiten numeros enteros.                       |\n");
                            }
                        } while(1);
                    }

                    for(i = 0; i < n - 1; i++)
                    {
                        intercambio = 0;
                        for(j = 0; j < n - 1 - i; j++)
                        {
                            if(arr[j] > arr[j + 1])
                            {
                                int temp2 = arr[j];
                                arr[j] = arr[j + 1];
                                arr[j + 1] = temp2;
                                intercambio = 1;
                            }
                        }
                        if(intercambio == 0)
                        {
                            break;
                        }
                    }

                    printf("| Arreglo ordenado:                                            |\n");
                    printf("| ");
                    for(i = 0; i < n; i++)
                    {
                        printf("%d ", arr[i]);
                    }
                    printf("                                              |\n");
                    printf("|-------------------------------------------------------------------|\n");
                }
                break;

            case 6:
                {
                    int n_m;
                    char entradaNum[100];
                    printf("|------------------ MERGE SORT ------------------------------|\n");

                    do {
                        printf("| Cuantos numeros quieres ordenar? ");
                        scanf("%s", entradaNum);
                        if(validarEntradaEntero(entradaNum)) {
                            n_m = atoi(entradaNum);
                            if(n_m > 0) {
                                break;
                            } else {
                                printf("| Error: Debe ser un numero positivo.                             |\n");
                            }
                        } else {
                            printf("| Error: Solo se permiten numeros.                                  |\n");
                        }
                    } while(1);

                    int *arr_m = (int *)malloc(n_m * sizeof(int));
                    printf("| Ingresa los %d numeros (solo numeros enteros):                |\n", n_m);
                    for(i=0; i<n_m; i++) {
                        do {
                            printf("| Numero %d: ", i+1);
                            scanf("%s", entradaNum);
                            if(validarEntradaEntero(entradaNum)) {
                                arr_m[i] = atoi(entradaNum);
                                break;
                            } else {
                                printf("| Error: Solo se permiten numeros enteros.                       |\n");
                            }
                        } while(1);
                    }

                    mergeSort(arr_m, 0, n_m - 1);

                    printf("| Arreglo ordenado por Merge Sort:                            |\n");
                    printf("| ");
                    for(i=0; i<n_m; i++) printf("%d ", arr_m[i]);
                    printf("                                              |\n");
                    printf("|-------------------------------------------------------------------|\n");
                    free(arr_m);
                }
                break;

            case 7:
                numeroaleatorio();
                break;

            case 8:
                registrarUsuario(usuarios, &totalUsuarios);
                break;

            case 9:
                eliminarUsuario(usuarios, &totalUsuarios);
                break;

            case 10:
                printf("| Saliendo del programa...                                          |\n");
                printf("|-------------------------------------------------------------------|\n");
                break;

            default:
                printf("| Numero invalido, por favor seleccione una opcion (1-10)          |\n");
                break;
        }
    } while(opcion != 10);

    return 0;
}
