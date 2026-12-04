
# Conjunto de Mandelbrot

Implementação do conjunto de Mandelbrot em C, desenvolvida como projeto acadêmico da disciplina de Infraestrutura de Software do curso de Ciência da Computação da CESAR School.

O projeto tem como objetivo comparar o desempenho da execução serial com diferentes estratégias de paralelização, utilizando OpenMP e POSIX Threads (Pthreads).

## Implementação

O conjunto de Mandelbrot é calculado a partir da relação de recorrência:

$$z_{n+1} = z_n^2 + c$$

Cada pixel da imagem é associado a um ponto no plano complexo. Sua intensidade é determinada pelo número de iterações realizadas até atingir o critério de escape ou o limite máximo estabelecido.

Foram implementadas quatro estratégias de processamento:

| Implementação | Estratégia |
|---|---|
| Serial | Processamento sequencial de todos os pixels. |
| OpenMP | Paralelização do laço de processamento utilizando a diretiva `parallel for`. |
| Pthreads 1 | Distribuição de blocos de linhas entre as threads. |
| Pthreads 2 | Distribuição de blocos de pixels do vetor linear entre as threads. |

Nas implementações com Pthreads, a criação e a sincronização das threads são realizadas por meio das funções `pthread_create()` e `pthread_join()`.

## Resultado visual

<p align="center">
  <img src="images/mandelbrot.png" alt="Conjunto de Mandelbrot" width="500">
</p>

<p align="center">
  <em>Imagem gerada pelo programa com resolução de 1000 × 1000 pixels e limite de 1000 iterações por pixel.</em>
</p>

## Tecnologias utilizadas

- C
- OpenMP
- POSIX Threads (Pthreads)
- Linux (WSL)
- GCC
- Makefile

## Funcionalidades

- Geração do conjunto de Mandelbrot em escala de cinza.
- Configuração da resolução e do número máximo de iterações.
- Definição da quantidade de threads.
- Execução serial e paralela.
- Medição dos tempos de processamento.
- Exportação das imagens no formato PGM.
- Validação de argumentos e tratamento de erros.

## Estrutura do projeto

```text
Conjunto-de-Mandelbrot/
├── images/
│   └── mandelbrot.png
├── main.c
├── Makefile
├── evidencias.log
├── .gitignore
└── README.md
```

## Compilação e execução

### Requisitos

- Linux ou WSL.
- Compilador GCC com suporte a OpenMP e Pthreads.
- Make.

Clone o repositório:

```bash
git clone https://github.com/arthurdalmeida/Conjunto-de-Mandelbrot.git
cd Conjunto-de-Mandelbrot
```

Compile o programa:

```bash
make
```

Execute:

```bash
./mandelbrot 1000 1000 1000 8
```

O programa recebe quatro argumentos:

| Argumento | Descrição |
|---|---|
| Largura | Largura da imagem em pixels. |
| Altura | Altura da imagem em pixels. |
| Iterações | Número máximo de iterações por pixel. |
| Threads | Quantidade de threads solicitadas para as implementações paralelas. |

## Análise de desempenho

### Ambiente de teste

| Especificação | Configuração |
|---|---|
| Processador | AMD Ryzen 7 7730U |
| Ambiente | Linux (WSL) |
| Resolução | 1000 × 1000 pixels |
| Limite de iterações | 1000 |
| Threads | 8 |

### Resultados

| Implementação | Tempo (s) | Speedup |
|---|---:|---:|
| Serial | 2,743334 | 1,00x |
| OpenMP | 0,929803 | 2,95x |
| Pthreads 1 | 0,907899 | 3,02x |
| **Pthreads 2** | **0,892318** | **3,07x** |

O tempo de processamento é medido por meio da função `omp_get_wtime()`, sem incluir a gravação das imagens em disco.

O speedup foi calculado pela razão entre o tempo de execução serial e o tempo de execução paralela:

$$Speedup = \frac{T_{serial}}{T_{paralelo}}$$

A implementação Pthreads 2 apresentou o menor tempo de processamento nesta execução, alcançando um speedup de 3,07x e uma redução de aproximadamente 67,47% no tempo de execução em relação à versão serial.

Os resultados correspondem a uma única execução e podem variar de acordo com o hardware e a carga do sistema.

## Validação dos resultados

A consistência das implementações foi verificada por meio do cálculo do hash SHA-256 dos arquivos PGM gerados.

```bash
sha256sum *.pgm
```

As quatro implementações produziram o mesmo hash:

```text
8314b04a62b75a8aac9eb0eb249ab8c22b21aa8431141a25049559be1cc752d9
```

A igualdade dos hashes confirma que as quatro estratégias produziram arquivos idênticos para os parâmetros testados, preservando o resultado do processamento independentemente da estratégia de paralelização utilizada.

## Arquivos gerados

Após a execução, são gerados os seguintes arquivos:

| Arquivo | Descrição |
|---|---|
| `mandelbrot_aao_serial.pgm` | Resultado da implementação serial. |
| `mandelbrot_aao_openmp.pgm` | Resultado da implementação com OpenMP. |
| `mandelbrot_aao_pthreads1.pgm` | Resultado da distribuição por linhas. |
| `mandelbrot_aao_pthreads2.pgm` | Resultado da distribuição por pixels. |
| `times.txt` | Tempos de processamento das quatro implementações. |

Para converter uma imagem PGM para PNG utilizando o ImageMagick:

```bash
mkdir -p images
convert mandelbrot_aao_serial.pgm images/mandelbrot.png
```

## Conceitos aplicados

- Programação paralela e concorrente.
- Multithreading.
- Criação e sincronização de threads.
- Distribuição de carga de trabalho.
- Compartilhamento de memória.
- Alocação dinâmica de memória.
- Computação numérica.
- Análise de desempenho e speedup.
- Validação da consistência dos resultados.

## Autor

Arthur de Almeida Oliveira

[GitHub](https://github.com/arthurdalmeida) | [LinkedIn](https://www.linkedin.com/in/arthurdalmeida/)
