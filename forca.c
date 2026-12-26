#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

int censura(char palavra[], char escondido[], int tamanho);
bool imprimir_erros(int quantidade_erro, char letras_erradas[]);
int checagem_erros(char palavra[], char escondido[], char letras_erradas[], char letra, int *faltantes, int *quantidade_erro);

int main()
{
    char palavra[100], escondido[100];
    int tamanho = 0;
    
    printf("Insira uma palavra:\n");
    fgets(palavra, 100, stdin);

    tamanho = censura(palavra, escondido, tamanho);

    system("reset");
    
    int quantidade_erro = 0, tentativa = 0, faltantes = 0;
    bool derrota = false;
    char letras_erradas[10] = {0}, letra;

    printf("\n Bem vindo a forca~ %s - %d letras\n", escondido, tamanho);

    while((strcmp(palavra, escondido) != 0))
    {   
        printf("\n Insira uma letra: ");
        scanf(" %c", &letra);

        faltantes = tamanho;

        derrota = imprimir_erros(checagem_erros(palavra, escondido, letras_erradas, letra, &faltantes, &quantidade_erro), letras_erradas);

        if(derrota == true)
            break;

        tentativa++;

        printf("\n~ %s: %d faltantes de %d letras\n", escondido, faltantes, tamanho);
    }

    if(derrota == false)
        printf("\nParabens :)\n");
    else
        printf("\n\nNao foi dessa vez :(\n");
    
    printf("\n Erros registrados = %d.\n Porcentagem faltante = %.2f%%\n", quantidade_erro, (faltantes * 100.0)/tamanho);

    return 0;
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

    printf("p: %s\n", palavra);

    //strncpy(escondido, palavra, i+1);
    strcpy(escondido, palavra);

    printf("e: %s\n", escondido);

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
