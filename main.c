#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <pthread.h>
#include <limits.h>
#include <errno.h>

typedef struct {
    int largura;
    int altura;
    int maximoIteracoes;
    int numThreads;
} configuracoes;

typedef struct {
    int inicio;
    int fim;
    int *imagem;
    configuracoes config;
} infoThreads;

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
        double proporcaoX = (double)x/(config.largura);
        *cReal = -2.0 + proporcaoX* 3.0;

        double proporcaoY = (double)y / (config.altura);
        *cImaginaria = -1.5 + proporcaoY* 3.0;
    
}

double tempo(){
    return omp_get_wtime();
}

int salvarTempo(double tempoSerial, double tempoOpenMP, double tempoPthread1, double tempoPthread2){
    FILE *arquivo = fopen("times.txt", "w");

    if (arquivo == NULL){
        return 1;
    }

    fprintf(arquivo, "Serial: %f\n", tempoSerial);
    fprintf(arquivo, "OpenMP: %f\n", tempoOpenMP);
    fprintf(arquivo, "Pthreads 1: %f\n", tempoPthread1);
    fprintf(arquivo, "Pthreads 2: %f\n", tempoPthread2);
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

void *executarPthread1(void *dados){
    infoThreads *info = (infoThreads *)dados;

    for (int i=info->inicio; i<info->fim; i++){
        for (int j=0; j<info->config.largura; j++){
            double cReal, cImaginaria;

            converterPixel(j, i, info->config, &cReal, &cImaginaria);
            int intensidade = calculoPixel(cReal, cImaginaria, info->config.maximoIteracoes);
            info->imagem[i * info->config.largura + j] = intensidade;
        }
    }
    return NULL;
}

int pthreads1(configuracoes config, int *imagem){
    pthread_t threads[config.numThreads];
    infoThreads infos[config.numThreads];

    int linhasThread = config.altura / config.numThreads;
    int criadas = 0;

    for (int i=0; i<config.numThreads; i++){
        infos[i].inicio = i* linhasThread;
        infos[i].fim = infos[i].inicio + linhasThread;

        if (i == config.numThreads -1){
            infos[i].fim = config.altura;
        }

        infos[i].imagem = imagem;
        infos[i].config = config;

        int resultado = pthread_create(&threads[i], NULL, executarPthread1, &infos[i]);

        if (resultado != 0){
            for (int j=0; j<criadas; j++){
                pthread_join(threads[j], NULL);
            }
            return 1;
        }
        criadas++;
    }

    int erroJoin = 0;

    for (int i=0; i<criadas; i++){
        int resultado = pthread_join(threads[i], NULL);

        if (resultado != 0){
            erroJoin = 1;
        }
    }

    if (erroJoin){
        return 1;
    }

    return 0;
}

void *executarPthread2(void *dados){
    infoThreads *info = (infoThreads *)dados;

    for (int i=info->inicio; i<info->fim; i++){
        int linha = i/info->config.largura;
        int coluna = i% info->config.largura;

        double cReal;
        double cImaginaria;

        converterPixel(coluna, linha, info->config, &cReal, &cImaginaria);

        int intensidade = calculoPixel(cReal, cImaginaria, info->config.maximoIteracoes);

        info->imagem[i] = intensidade;
    }
    return NULL;
}

int pthreads2(configuracoes config, int *imagem){
    pthread_t threads[config.numThreads];
    infoThreads infos[config.numThreads];

    int totalPixels = config.largura * config.altura;
    int pixelsThread = totalPixels / config.numThreads;

    int qtdCriadas = 0;

    for (int i=0; i<config.numThreads; i++){
        infos[i].inicio = i*pixelsThread;
        infos[i].fim = infos[i].inicio + pixelsThread;

        if (i == config.numThreads -1){
            infos[i].fim = totalPixels;
        }

        infos[i].imagem = imagem;
        infos[i].config = config;

        int resultado = pthread_create(&threads[i], NULL, executarPthread2, &infos[i]);

        if (resultado != 0){
            for (int j=0; j<qtdCriadas; j++){
                pthread_join(threads[j], NULL);
            }
            return 1;
        }
        qtdCriadas++;
    }
    int erroJoin = 0;

    for (int i=0; i<qtdCriadas; i++){
        int resultado = pthread_join(threads[i], NULL);

        if (resultado != 0){
            erroJoin = 1;
        }
    }

    if (erroJoin){
        return 1;
    }
    return 0;
}

int salvarImagem(configuracoes config, int *imagem, char *nomeDoArquivo){
    FILE *arquivo = fopen(nomeDoArquivo, "w");

    if (arquivo == NULL){
        return 1;
    }

    fprintf(arquivo, "P2\n%d %d\n255\n", config.largura, config.altura);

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
        fprintf(stderr, "numero incorreto de argumentos\n");
        return 1;
    }

    char *fim;

    errno = 0;
    long largura = strtol(argv[1], &fim, 10);

    if (errno != 0 || *fim != '\0' || largura <= 0 || largura > INT_MAX){
        fprintf(stderr, "largura invalida\n");
        return 1;
    }

    errno = 0;
    long altura = strtol(argv[2], &fim, 10);

    if (errno != 0 || *fim != '\0' || altura <= 0 || altura > INT_MAX){
        fprintf(stderr, "altura invalida\n");
        return 1;
    }

    errno = 0;
    long maximoIteracoes = strtol(argv[3], &fim, 10);

    if (errno != 0 || *fim != '\0' || maximoIteracoes <= 0 || maximoIteracoes > INT_MAX){
        fprintf(stderr, "numero maximo de iteracoes invalido\n");
        return 1;
    }


    errno = 0;
    long numThreads = strtol(argv[4], &fim, 10);

    if (errno != 0 || *fim != '\0' || numThreads <= 0 || numThreads > INT_MAX){
        fprintf(stderr, "numero de threads invalido\n");
        return 1;
    }

    config.largura = (int)largura;
    config.altura = (int)altura;
    config.maximoIteracoes = (int)maximoIteracoes;
    config.numThreads = (int)numThreads;

    int *imagem = malloc(config.largura* config.altura * sizeof(int));

    if (imagem == NULL){
        fprintf(stderr, "erro na alocacao de memoria\n");
        return 1;
    }


    double inicioSerial = tempo();
    executarSerial(config, imagem);
    double tempoSerial = tempo() - inicioSerial;


    if (salvarImagem(config, imagem, "mandelbrot_aao_serial.pgm") != 0){
        fprintf(stderr, "erro ao criar arquivo de saida serial\n");
        free(imagem);
        return 1;
    }
    


    double inicioOpenMP = tempo();
    executarOpenMP(config, imagem);
    double tempoOpenMP = tempo() - inicioOpenMP;

    if (salvarImagem(config, imagem, "mandelbrot_aao_openmp.pgm") != 0){
        fprintf(stderr, "erro ao criar arquivo de saida openmp\n");
        free(imagem);
        return 1;
    }
    
    
    
    double inicioPthread1 = tempo();
    if (pthreads1(config, imagem) != 0){
        fprintf(stderr, "erro na criacao ou sincronizacao das threads pthreads1\n");
        free(imagem);
        return 1;
    }

    double tempoPthread1 = tempo() - inicioPthread1;


    if (salvarImagem(config, imagem, "mandelbrot_aao_pthreads1.pgm") != 0){
        fprintf(stderr, "erro ao criar arquivo de saida pthreads1\n");
        free(imagem);
        return 1;
    }



    double inicioPthread2 = tempo();

    if (pthreads2(config, imagem) != 0){
        fprintf(stderr, "erro na criacao ou sincronizacao das threads pthreads2\n");
        free(imagem);
        return 1;
    }

    double tempoPthread2 = tempo() - inicioPthread2;

    if (salvarImagem(config, imagem, "mandelbrot_aao_pthreads2.pgm") != 0){
        fprintf(stderr, "erro ao criar arquivo de saida pthreads2\n");
        free(imagem);
        return 1;
    }
    

    
    if (salvarTempo(tempoSerial, tempoOpenMP, tempoPthread1, tempoPthread2) != 0){
        fprintf(stderr, "erro ao criar arquivo de tempos\n");
        free(imagem);
        return 1;
    }


    free(imagem);

    return 0;
}