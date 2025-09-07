// Pedro Aires Ferreira da Silva Arantes
// 12221ECP002
// Multiplicação de duas matrizes utilizando alocação dinâmica

// Bibliotecas

#include <stdio.h>
#include <stdlib.h>

// Funções

// Alocar dinâmicamente
int **AlocDinMatriz(int linha, int coluna)
{
    int **matriz = (int **)malloc(linha * sizeof(int *));

    if (matriz == NULL)
    {
        printf("Erro na alocação dinâmica de memória para as linhas da matriz.\r\n");
        exit(1);
    }

    for (int i = 0; i < linha; i++)
    {
        matriz[i] = (int *)malloc(coluna * sizeof(int));

        if (matriz[i] == NULL)
        {
            printf("Erro na alocação dinâmica para as colunas da memória.\r\n");
            exit(1);
        }
    }

    return matriz;
}

// Receber do usuário os elementos da matriz
void RecebeMatriz(int **matriz, int linha, int coluna)
{
    for (int i = 0; i < linha; i++)
    {
        for (int j = 0; j < coluna; j++)
        {
            scanf("%d", &matriz[i][j]);
        }
    }
}

// Imprimir matriz
void PrintMatriz(int **matriz, int linha, int coluna)
{
    for (int i = 0; i < linha; i++)
    {
        for (int j = 0; j < coluna; j++)
        {
            if (j != coluna - 1) // Se não for o último elemento da linha, dá espaço pra printar o próximo
            {
                printf("%d ", matriz[i][j]);
            }
            else // Se for o último elemento da linha, só printa ele sem espaço
            {
                printf("%d", matriz[i][j]);
            }
        }
        if (i != linha - 1) // Se não for a última linha, dá \r\n para pular pra próxima linha no print
        {
            printf("\r\n");
        }
    }
}

// Multiplicação de matriz
int **MultMatriz(int **A, int linhaA, int colunaA, int **B, int linhaB, int colunaB)
{
    if (colunaA != linhaB)
    {
        printf("As matrizes nao podem ser multiplicadas, pois o numero de colunas de A nao e igual ao numero de linhas de B.\r\n");
        exit(EXIT_FAILURE);
    }

    int **resultado = AlocDinMatriz(linhaA, colunaB);

    for (int i = 0; i < linhaA; i++)
    {
        for (int j = 0; j < colunaB; j++)
        {
            resultado[i][j] = 0;
            for (int k = 0; k < colunaA; k++)
            {
                resultado[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    return resultado;
}

// Desalocar a matriz
void DesalocDinMatriz(int **matriz, int linha)
{
    for (int i = 0; i < linha; ++i)
    {
        free(matriz[i]);
    }
    free(matriz);
}

// MAIN
int main(void)
{
    int lA, cA, lB, cB;

    // Dimensões e criação A
    scanf("%d %d", &lA, &cA);

    int **A = AlocDinMatriz(lA, cA);

    RecebeMatriz(A, lA, cA);

    // Dimensões e criação B
    scanf("%d %d", &lB, &cB);

    int **B = AlocDinMatriz(lB, cB);

    RecebeMatriz(B, lB, cB);

    // Multiplicando A e B
    int **resultado = MultMatriz(A, lA, cA, B, lB, cB);

    // Printando resultados
    printf("%d %d\r\n", lA, cB);
    PrintMatriz(resultado, lA, cB);

    // Desalocando
    DesalocDinMatriz(A, lA);
    DesalocDinMatriz(B, lB);
    DesalocDinMatriz(resultado, lA);

    return 0;
}
// END