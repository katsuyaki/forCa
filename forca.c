#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

void inicio(char palavra[], int aleatorio);
void palavra_aleatoria(char substituto[], int aleatorio);
void imprimir_dicas(int valor_dica, int quantidade_erro);
int censura(char palavra[], char escondido[], int tamanho);
bool imprimir_erros(int quantidade_erro, char letras_erradas[]);
int checagem_erros(char palavra[], char escondido[], char letras_erradas[], char letra, int *faltantes, int *quantidade_erro);
void imprimir_desenho(int quantidade_erro);

int main()
{
    srand(time(NULL));

    int aleatorio = rand() % 118;

    char palavra[100], escondido[100];
    int tamanho = 0;

    inicio(palavra, aleatorio);
    tamanho = censura(palavra, escondido, tamanho);

    system("reset");
    
    int quantidade_erro = 0, tentativa = 0, faltantes = 0;
    bool derrota = false;
    char letras_erradas[10] = {0}, letra;
    
    imprimir_desenho(quantidade_erro);
    printf("\n Bem vindo a forca~ %s - %d letras\n", escondido, tamanho);

    while((strcmp(palavra, escondido) != 0))
    {   
        printf("\n Insira uma letra: ");
        scanf(" %c", &letra);
        
        system("reset");

        faltantes = tamanho;

        derrota = imprimir_erros(checagem_erros(palavra, escondido, letras_erradas, letra, &faltantes, &quantidade_erro), letras_erradas);

        imprimir_dicas(aleatorio, quantidade_erro);
        imprimir_desenho(quantidade_erro);
        
        if(derrota == true)
            break;

        tentativa++;

        printf("\n~ %s: %d faltantes de %d letras\n", escondido, faltantes, tamanho);
    }

    if(derrota == false)
        printf("\nParabens :)\n");
    else
        printf("\n\nNao foi dessa vez :(\n");
    
    printf(" A palavra era %s\n", palavra);
    printf("\n Erros registrados = %d.\n Porcentagem faltante = %.2f%%\n", quantidade_erro, (faltantes * 100.0)/tamanho);

    return 0;
}

void inicio(char palavra[], int aleatorio)
{
    int escolha = 1, c;
    char substituto[100];

    printf("(1) Jogar com amigos\n(2) Jogar com palavras ja definidas\n(3) Sair do jogo\n");
    scanf("%d", &escolha);

    while(escolha > 3 || escolha < 1)
    {
        printf("\nInsira resposta valida\n");
        scanf("%d", &escolha);
    }

    while((c = getchar()) != '\n' && c != EOF); //limpando buffer por causa do scanf

    switch(escolha)
    {
        case 1:
            printf("Insira uma palavra: ");
            fgets(substituto, 100, stdin);
            strcpy(palavra, substituto);
            break;

        case 2:
            palavra_aleatoria(substituto, aleatorio);
            strcpy(palavra, substituto);
            break;

        case 3:
            exit(0);
    }
}

void palavra_aleatoria(char substituto[], int aleatorio)
{
    FILE *fponteiro;

    char tudo[1000000], substituto2[100];
    
    fponteiro = fopen("forca.txt", "r");

    fprintf(fponteiro, "\nf\n");

    //ainda e preciso resolver em caso de NULL

    fgets(tudo, 1000000, fponteiro);

    int i = 0;
    char *ponteiro, *fim;
    long numero;
    bool encontrado = false;

    ponteiro = tudo;

    while(*ponteiro != '.' && encontrado == false)
    {
        i = 0;

        while(1)
        {
            if(isdigit(*ponteiro))
            {
                numero = strtol(ponteiro, &fim, 10);
                ponteiro = fim;

                break;
            }
            
            else if(numero == aleatorio)
            {
                if(encontrado == false)
                    ponteiro++; //retira o ' ' uma unica vez
                
                substituto2[i] = *ponteiro;
                encontrado = true;

                if(*ponteiro == ';' || *ponteiro == '.')
                {
                    substituto2[i] = '\0'; //final
                    break;
                }
            }

            ponteiro++;
            i++;
        }
    }

    strcpy(substituto, substituto2);

    fclose(fponteiro);
}

void imprimir_dicas(int valor_dica, int quantidade_erro)
{
    if(quantidade_erro >= 2)
    {
        printf("\nDica:");

        if(valor_dica >= 0 && valor_dica < 24)
        {
            printf(" Comida");
        }
        else if(valor_dica < 44)
        {
            printf(" Animal:");
        }
        else if(valor_dica < 63)
        {
            printf(" Ocupacao");
        }
        else
        {
            printf(" Relacionado a estudos");
        } 
    }
}

int censura(char palavra[], char escondido[], int tamanho)
{
    int i = 0;

    palavra[strcspn(palavra, "\n")] = '\0';
    //sem \n

    if(palavra[i] != '\0')
    {
        palavra[i] = tolower(palavra[i]);
        i++;
    }//string para minuscula

    strcpy(escondido, palavra);

    while(palavra[tamanho] != '\0')
    {
        if(isalpha(escondido[tamanho]) != 0)
        {
            escondido[tamanho] = '_';
        }
        
        tamanho++;
    }

    return tamanho;
}

bool imprimir_erros(int quantidade_erro, char letras_erradas[])
{
    int i = 0;

    printf("\n~ Vida: %d", 6 - quantidade_erro);

    if(quantidade_erro != 0)
    {
        printf("\n~ Erros: %c", letras_erradas[i]);

        i++;

        while(i <= quantidade_erro)
        {
            printf(" %c", letras_erradas[i]);
            i++;
        }
    }

    if(quantidade_erro == 6) //derrota!
    {
        return true;
    }

    return false;
}

int checagem_erros(char palavra[], char escondido[], char letras_erradas[], char letra, int *faltantes, int *quantidade_erro)
{
    int i = 0;
    bool erro = true;
    
    letra = tolower(letra);

    while(palavra[i] != '\0')
    {
        if(palavra[i] == letra)
        {
            escondido[i] = letra;
            erro = false;
        }

        if(palavra[i] == escondido[i])
        {
            *faltantes -= 1;
        }

        i++;
    }

    if(erro == true)
    {
        letras_erradas[*quantidade_erro] = letra;
        *quantidade_erro += 1;
    }

    return *quantidade_erro;
}

void imprimir_desenho(int quantidade_erro)
{
    printf("\n ▄▄▄▄▄▄▄\n       █");
    
    switch(quantidade_erro)
    {
        case 1:
            printf("\n     ▄▄▄▄▄▄\n");
            printf("   ▄▀      ▀▄\n");
            printf("   █  ▒   ▒ █\n");
            printf("   ▀▄      ▄▀\n\n\n\n\n\n\n");
            break;
        
        case 2:
            printf("\n     ▄▄▄▄▄▄\n");
            printf("   ▄▀      ▀▄\n");
            printf("   █  ▒   ▒ █\n");
            printf("   ▀▄      ▄▀\n");
            printf("     ▀▀▀▀▀▀   \n");
            printf("     ▄   ▄\n");
            printf("     █   █\n");
            printf("     █   █\n\n\n");
            break;
        
        case 3:
            printf("\n     ▄▄▄▄▄▄\n");
            printf("   ▄▀      ▀▄\n");
            printf("   █  ▒   ▒ █\n");
            printf("▀▄ ▀▄      ▄▀\n");
            printf("  ▀▄ ▀▀▀▀▀▀\n");
            printf("    ▀▄   ▄\n");
            printf("     █   █\n");
            printf("     █   █\n\n\n");
            break;

        case 4:
            printf("\n     ▄▄▄▄▄▄\n");
            printf("   ▄▀      ▀▄\n");
            printf("   █  ▒   ▒ █\n");
            printf("▀▄ ▀▄      ▄▀▄▀\n");
            printf("  ▀▄ ▀▀▀▀▀▀▄▀   \n");
            printf("    ▀▄   ▄▀\n");
            printf("     █   █\n");
            printf("     █   █\n\n\n");
            break;

        case 5:
            printf("\n     ▄▄▄▄▄▄\n");
            printf("   ▄▀      ▀▄\n");
            printf("   █  ▒   ▒ █\n");
            printf("▀▄ ▀▄      ▄▀▄▀\n");
            printf("  ▀▄ ▀▀▀▀▀▀▄▀   \n");
            printf("    ▀▄   ▄▀\n");
            printf("     █   █\n");
            printf("     █   █\n");
            printf("   ▄▀ \n");
            printf(" ▄▀ \n");
            break;

        case 6:
            printf("\n     ▄▄▄▄▄▄\n");
            printf("   ▄▀      ▀▄\n");
            printf("   █  X   X █\n");
            printf("▀▄ ▀▄      ▄▀▄▀\n");
            printf("  ▀▄ ▀▀▀▀▀▀▄▀   \n");
            printf("    ▀▄   ▄▀\n");
            printf("     █   █\n");
            printf("     █   █\n");
            printf("   ▄▀     ▀▄\n");
            printf(" ▄▀         ▀▄\n");
            break;

        default:
            printf("\n\n\n\n\n\n\n\n\n\n");
    }
}
