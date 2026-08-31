#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

typedef struct {
    int largura;
    int altura;
    int maximoIteracoes;
    int numThreads;
} configuracoes;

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

void converterPixel(int x, int y, configuracoes config, double *cReal, double *cImaginaria){
    if (config.largura == 1){
        *cReal = -2.0;
    }

    else{
        double proporcaoX = (double)x/(config.largura -1);
        *cReal = -2.0 + proporcaoX* 3.0;
    }
    
    if (config.altura == 1){
        *cImaginaria = -1.5;
    }

    else{
        double proporcaoY = (double)y / (config.altura -1);
        *cImaginaria = -1.5 + proporcaoY* 3.0;
    }
    
}

double tempo(){
    return omp_get_wtime();
}

int salvarTempo(double tempoSerial, double tempoOpenMP){
    FILE *arquivo = fopen("times.txt", "w");

    if (arquivo == NULL){
        printf("erro ao abrir o arquivo\n");
        return 1;
    }

    fprintf(arquivo, "Serial: %f\n", tempoSerial);
    fprintf(arquivo, "OpenMP: %f\n", tempoOpenMP);
    fclose(arquivo);

    return 0;
}

void executarSerial(configuracoes config, int *imagem){
    for (int i=0; i<config.altura; i++){
        for (int j=0; j<config.largura; j++){
            double cReal;
            double cImaginaria;

            converterPixel(j, i, config, &cReal, &cImaginaria);

            int intensidade = calculoPixel(cReal, cImaginaria, config.maximoIteracoes);

            imagem[i * config.largura + j] = intensidade;
        }
    }
}

void executarOpenMP(configuracoes config, int *imagem){

    #pragma omp parallel for num_threads(config.numThreads)
    for (int i=0; i<config.altura; i++){
        for (int j=0; j<config.largura; j++){
            double cReal;
            double cImaginaria;
            converterPixel(j, i, config, &cReal, &cImaginaria);
            int intensidade = calculoPixel(cReal, cImaginaria, config.maximoIteracoes);
            imagem[i * config.largura + j] = intensidade;
        }
    }
}

int salvarImagem(configuracoes config, int *imagem, char *nomeDoArquivo){
    FILE *arquivo = fopen(nomeDoArquivo, "w");

    if (arquivo == NULL){
        printf("erro ao abrir arquivo\n");
        return 1;
    }

    for (int i=0; i<config.altura; i++){
        for (int j=0; j<config.largura; j++){
            fprintf(arquivo, "%d", imagem[i * config.largura + j]);
            if (j <config.largura - 1){
                fprintf(arquivo, " ");
            }    
        }
        fprintf(arquivo, "\n");
    }
    fclose(arquivo);
    return 0;
}

int main(int argc, char *argv[]){
    configuracoes config;

    if (argc != 5){
        printf("os argumentos sao invalidos\n");
        return 1;
    }

    config.largura = atoi(argv[1]);
    config.altura = atoi(argv[2]);
    config.maximoIteracoes = atoi(argv[3]);
    config.numThreads = atoi(argv[4]);

    if (config.altura <= 0 || config.largura <= 0 || config.maximoIteracoes <= 0 || config.numThreads <= 0){
        printf("valores invalidos\n");
        return 1;
    }

    int *imagem = malloc(config.largura* config.altura * sizeof(int));

    if (imagem == NULL){
        printf("imagem nao foi alocada\n");
        return 1;
    }


    double inicioSerial = tempo();
    executarSerial(config, imagem);
    double tempoSerial = tempo() - inicioSerial;


    if (salvarImagem(config, imagem, "mandelbrot_aao_serial.pgm") != 0){
        free(imagem);
        return 1;
    }



    double inicioOpenMP = tempo();
    executarOpenMP(config, imagem);
    double tempoOpenMP = tempo() - inicioOpenMP;

    if (salvarImagem(config, imagem, "mandelbrot_aao_openmp.pgm") != 0){
        free(imagem);
        return 1;
    }

    if (salvarTempo(tempoSerial, tempoOpenMP) != 0){
        free(imagem);
        return 1;
    }
    
    free(imagem);

    return 0;
}