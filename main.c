#include <stdio.h>
#include <stdlib.h>

int calculoPixel(double cReal, double cImaginaria, int maximoIteracoes){
    double zReal = 0.0;
    double zImaginaria = 0.0;
    int contIteracoes = 0;
    int intensidade = 0;

    while (contIteracoes < maximoIteracoes && zReal * zReal + zImaginaria * zImaginaria <=4){
        double novoReal = zReal *zReal - zImaginaria* zImaginaria + cReal;
        double novoImaginario = 2 * zReal * zImaginaria + cImaginaria;

        zReal = novoReal;
        zImaginaria = novoImaginario;

        contIteracoes++;
    }

    intensidade = (contIteracoes * 255) / maximoIteracoes;

    return intensidade;
}

void converterPixel(int x, int y, int largura, int altura, double *cReal, double *cImaginaria){
    double proporcaoX = (double)x/(largura -1);
    *cReal = -2.0 + proporcaoX* 3.0;

    double proporcaoY = (double)y / (altura -1);
    *cImaginaria = -1.5 + proporcaoY* 3.0;
}

void executarSerial(int largura, int altura, int maximoIteracoes, int *imagem){
    for (int i=0; i<altura; i++){
        for (int j=0; j<largura; j++){
            double cReal;
            double cImaginaria;

            converterPixel(j, i, largura, altura, &cReal, &cImaginaria);

            int intensidade = calculoPixel(cReal, cImaginaria, maximoIteracoes);

            imagem[i * largura + j] = intensidade;
        }
    }
}

int salvarImagem(int largura, int altura, int *imagem){
    FILE *arquivo = fopen("mandelbrot_aao_serial.pgm", "w");

    if (arquivo == NULL){
        printf("erro ao abrir arquivo\n");
        return 1;
    }

    for (int i=0; i<altura; i++){
        for (int j=0; j<largura; j++){
            fprintf(arquivo, "%d ", imagem[i * largura + j]);       
        }
        fprintf(arquivo, "\n");
    }
    fclose(arquivo);
    return 0;
}

int main(int argc, char *argv[]){
    int largura, altura, maximoIteracoes, numThreads;

    if (argc != 5){
        printf("os argumentos sao invalidos\n");
        return 1;
    }

    largura = atoi(argv[1]);
    altura = atoi(argv[2]);
    maximoIteracoes = atoi(argv[3]);
    numThreads = atoi(argv[4]);

    if (altura <= 0 || largura <= 0 || maximoIteracoes <= 0 || numThreads <= 0){
        printf("valores invalidos\n");
        return 1;
    }

    int *imagem = malloc(largura* altura * sizeof(int));

    if (imagem == NULL){
        printf("imagem nao foi alocada");
        return 1;
    }

    executarSerial(largura, altura, maximoIteracoes, imagem);

    if (salvarImagem(largura, altura, imagem) != 0){
        free(imagem);
        return 1;
    }

    free(imagem);

    return 0;
}