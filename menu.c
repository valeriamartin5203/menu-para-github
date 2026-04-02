#include <stdio.h>
#include <stdlib.h>
#include <time.h>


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


void numeroaleatorio()
{
    float numero=0, numerorandomul=0, numerorandomdiv=0, numerorandomsum=0, numerorandomres=0, arre[6], temp;
    int i=0, j=0;


    for(i=0; i < 7; i++)
    {
        printf("por favor propociona un numero\n");
        scanf("%f", &numero);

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





        printf("el numero que esta en la posicion %i es el %.2f\n", i, arre[i]);


    }//fin del llenado del arreglo

    // escribir arreglo
    printf("\n");
    printf("arreglo\n");

    for(i=0; i < 7; i++)
    {
        printf("%.2f ", arre[i]);
    }

    // burbuja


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


    printf("\n");
    printf("arreglo ordenado\n");


      for(i=0; i < 7; i++)
    {
        printf("%.2f ", arre[i]);
    }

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

int main()
{
    int opcion=0, numero[52], simbolo[52];
    float arreglo[4], temp;
    int i=0, j=0, r=0;



    do
    {
        printf("\n");
        printf("bienvenido por favor selecciona algunas de las siguientes opciones\n");
        printf("1-informacion de los tipos de datos de c (burbuja)\n");
        printf("2-acomodar 5 numeros de manera ascendente\n");
        printf("3-parte 1 de acomodo de las cartas (solo las 6)\n");
        printf("4-Parte 2 de acomodo de barraja (todo el mazo)\n");
        printf("5- burbuja mejorado\n");
        printf("6- merge sort\n");
        printf("7- numero aleatorio\n");
        printf("8-salir\n");
        scanf("%i", &opcion);
        printf("\n");

        switch(opcion)
        {
            case 1:
                printf("Que es tipo de dato?\n");
                printf("Los tipos de datos definen el conjunto de valores que puede tomar una variable,\n");
                printf("la memoria que ocupa y las operaciones que se pueden realizar.\n\n");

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



                printf("\n\nexisten otros tipos de datos los cuales son\n\n");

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
                    for(i=0; i < 5; i++)
                    {
                        printf("ingrese los numero por favor \n");
                        scanf("%f", &arreglo[i]);
                    }

                    for(i=0; i < 5; i++)
                    {
                        printf("%.2f\n", arreglo[i]);
                    }

                    printf("--------------------------------------------------------\n");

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



                    for(i=0; i < 5; i++)
                    {
                        printf("%.2f\n", arreglo[i]);
                    }
                break;
            case 3:
                    printf("--------------------------------------------------------------agregar valor\n"); //agregar valor

                    float arreglo[3], temp=0;
                    int i, j, opcion=0, arreglo2[3], tarjeta;


                    for(i=0; i < 4; i++)
                    {
                        printf("por favor seleccione el simbolo de la carta numero %i (solo se cuentan las tarjetas 6) \n", i+1);
                        printf("1-pica\n2-trebol\n3-corazon\n4-diamante\n");
                        scanf("%i", &opcion);

                        switch(opcion)
                        {
                            case 1:
                                arreglo2[i] = 1;
                                break;
                            case 2:
                                arreglo2[i] = 2;
                                break;
                            case 3:
                                arreglo2[i] = 3;
                                break;
                            case 4:
                                arreglo2[i] = 4;
                                break;
                            default:
                                printf("error");
                        }
                    }

                    printf("--------------------------------------------------------------ver si recibe\n"); //ver si recibe


                    for(i=0; i < 4; i++)
                        {
                            printf("%i\n", arreglo2[i]);
                        }

                     printf("--------------------------------------------------------------acomodo\n"); //acomodo

                        for(i=0; i < 4; i++)
                        {
                            for(j=0; j < 4; j++)
                            {
                                if(arreglo2[j + 1] > arreglo2[j])
                                {
                                    temp = arreglo2[j];
                                    arreglo2[j] = arreglo2[j + 1];
                                    arreglo2[j + 1] = temp;
                                }
                            }
                        }


                    for(i=0; i < 4; i++)
                    {
                        printf("%i\n", arreglo2[i]);
                    }

                    printf("--------------------------------------------------------------\n"); //escribir los simbolos
                    printf("su acomodo seria el siguiente:\n");

                    for(i=0; i < 4; i++);
                    {
                        for(j=0; j<4; j++)
                        {
                            printf("6 ");

                            if(arreglo2[j] == 1)
                            {
                                printf("diamante\n");
                            }
                            if( arreglo2[j] == 2)
                            {
                                printf("corazon\n");
                            }
                            if(arreglo2[j] == 3)
                            {
                                printf("trebol\n");
                            }
                            if(arreglo2[j] == 4)
                            {
                                printf("pica\n");
                            }

                        }
                    }
                break;

            case 4:
                srand(time(NULL)); //para los numero randoms

                for(i = 1; i <= 4; i++) //llenar los datos
                {
                    for(int k = 1; k <= 13; k++)
                    {
                        numero[j] = k;
                        simbolo[j] = i;
                        j++;
                    }
                }

                for(i=0; i < 52; i++)  //en esta parte lo revuelves
                {
                    r = rand()%52;

                    temp = numero[i];
                    numero[i] = numero[r];
                    numero[r] = temp;

                    temp = simbolo[i];
                    simbolo[i] = simbolo[r];
                    simbolo[r] = temp;
                }

                printf("--------------------------------------------------------\n\n");
                printf("antes de acomodar las cartas\n");

                  for(i=0; i < 52; i++)
                {
                    printf("\n");
                    if(numero[i] < 11)
                    {
                        printf("la carta numero %i es: %i de ", i+1, numero[i]);
                    }
                    if(numero[i] == 11)
                    {
                        printf("la carta numeo %i es el jack de ", i+1);
                    }
                    if(numero[i] == 12)
                    {
                        printf("la carta numeo %i es el queen de ", i+1);
                    }
                    if(numero[i] == 13)
                    {
                        printf("la carta numeo %i es el king de ", i+1);
                    }
                     if(numero[i] == 1)
                    {
                        printf("la carta numeo %i es el As de ", i+1);
                    }

                    if(simbolo[i]==1)
                    {
                        printf("pica");
                    }
                    if(simbolo[i]==2)
                    {
                        printf("trebo");
                    }
                    if(simbolo[i]==3)
                    {
                        printf("corazon");
                    }
                    if(simbolo[i]==4)
                    {
                        printf("diamante");
                    }

                }

                printf("\n");
                printf("--------------------------------------------------------\n\n");




                for(i=0; i < 51; i++) //acomodar los datos
                {
                    for(j=0; j < 51; j++)
                    {
                        if(numero[j+1] < numero[j]) //si es mayor cambia con el simbolo
                        {
                            temp = numero[j];
                            numero[j] = numero[j+1];
                            numero[j+1] = temp;

                            temp = simbolo[j];
                            simbolo[j] = simbolo[j+1];
                            simbolo[j+1] = temp;

                        }
                        if(numero[j+1] == numero[j]) //si es igual ve que simbolo es mas grande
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

                printf("--------------------------------------------------------\n\n");
                printf("arreglando las cartas\n");

                for(i=0; i < 52; i++)
                {
                    printf("\n");
                    if(numero[i] < 11 && numero[i] > 1)
                    {
                        printf("la carta numero %i es: %i de ", i+1, numero[i]);
                    }
                    if(numero[i] == 11)
                    {
                        printf("la carta numero %i es el jack de ", i+1);
                    }
                    if(numero[i] == 12)
                    {
                        printf("la carta numero %i es el queen de ", i+1);
                    }
                    if(numero[i] == 13)
                    {
                        printf("la carta numero %i es el king de ", i+1);
                    }
                     if(numero[i] == 1)
                    {
                        printf("la carta numero %i es el As de ", i+1);
                    }

                    if(simbolo[i]==1)
                    {
                        printf("pica");
                    }
                    if(simbolo[i]==2)
                    {
                        printf("trebo");
                    }
                    if(simbolo[i]==3)
                    {
                        printf("corazon");
                    }
                    if(simbolo[i]==4)
                    {
                        printf("diamante");
                    }




                }
                printf("\n");
                break;

          case 5:
            {
                int arr[5];
                int n = 5;
                int intercambio;

                printf("Ingresa 5 numeros:\n");

                for(i = 0; i < n; i++)
                {
                    scanf("%d", &arr[i]);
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

                printf("Arreglo ordenado:\n");
                for(i = 0; i < n; i++)
                {
                    printf("%d ", arr[i]);
                }
                printf("\n");
            }
            break;

            case 6:
                {
                    int n_m;
                    printf("¿Cuantos numeros quieres ordenar con Merge Sort? ");
                    scanf("%d", &n_m);
                    int *arr_m = (int *)malloc(n_m * sizeof(int));
                    printf("Ingresa los %d numeros:\n", n_m);
                    for(i=0; i<n_m; i++) scanf("%d", &arr_m[i]);

                    mergeSort(arr_m, 0, n_m - 1);

                    printf("Arreglo ordenado por Merge Sort:\n");
                    for(i=0; i<n_m; i++) printf("%d ", arr_m[i]);
                    printf("\n");
                    free(arr_m);
                }
                break;
            case 7:
                numeroaleatorio();
                break;
            case 8:
                printf("saliendo......");
                break;
            default:
                printf("numero invalido por favor seleccione otro");
                break;
        }
    }while(opcion!=8);

    return 0;
}
