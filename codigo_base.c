#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define TAM_NOME 60
#define NORMAL 0
#define ATENCAO 1
#define CRITICA 2

typedef struct {
    float tempo;
    float rpm;
    float temperatura;
    float vibracao;
} Amostra;

typedef struct {
    char maquina[TAM_NOME];
    float rpmNominal;
    float tempLimite;
    float vibLimite;
    int quantidade;
    Amostra *amostras;
} Ensaio;

typedef struct {
    float medias[3];
    float extremos[3][2];
    int contagem[3];
} Resumo;

int carregarEnsaio(const char *nomeArquivo, Ensaio *ensaio){
    //abrir o arquivo
    FILE *arquivo;
    arquivo = fopen(nomeArquivo, "r");

    if(arquivo == NULL){
        printf("Erro ao abrir o arquivo.\n");
        return 1;
    } else{
    printf("abriu");
    }

    //ler o arquivo
    if(fscanf(arquivo, "%59s", ensaio->maquina) !=1 ||
       fscanf(arquivo, "%f %f %f",
               &ensaio->rpmNominal,
               &ensaio->tempLimite,
               &ensaio->vibLimite) !=3 ||
       fscanf(arquivo, "%d", &ensaio->quantidade) !=1
    ){
        printf("Erro ao ler o arquivo.\n");
        fclose(arquivo);
        return 1;
    } else{
        printf("Leitura do arquivo feita com sucesso");
    }

    //alocar memoria dinamicamente
    ensaio->amostras = malloc(ensaio->quantidade * sizeof(Amostra));
    if (ensaio->amostras== NULL){
        printf("Erro ao alocar memoria.\n");
        fclose(arquivo);
        return 1;
    } else{
        printf("Memoria alocado com sucesso");
    }

    //Ler as amostras
    for(int i=0; i<ensaio->quantidade; i++){
        if(fscanf(arquivo, "%f %f %f %f",
            &ensaio->amostras[i].tempo,
            &ensaio->amostras[i].rpm,
            &ensaio->amostras[i].temperatura,
            &ensaio->amostras[i].vibracao) != 4
        ){
            printf("Erro ao ler as amostras.\n");
            liberarEnsaio(ensaio);
            fclose(arquivo);
            return 1;
        } else{
            printf("Leitura das amostras concluida com sucesso.\n");
        }
    }

    fclose(arquivo);
    return 0;
}

int classificarAmostra(const Amostra *a, const Ensaio *ensaio){
    //calcular o desvio e testando em qual estado esta a amostra
    float desvio = (a->rpm - ensaio->rpmNominal)/ ensaio->rpmNominal;
    if(desvio<0){
        desvio = desvio*(-1);
    }
    if(a->temperatura >= ensaio->tempLimite || a->vibracao >= ensaio->vibLimite || desvio >= 0.1){
        return CRITICA;
    } else if(a->temperatura >= (ensaio->tempLimite)*90/100|| a->vibracao >= (ensaio->vibLimite)*80/100 || desvio >= 0.05){
        return ATENCAO;
    } else{
        return NORMAL;
    }
}
void calcularResumo(const Ensaio *ensaio, Resumo *resumo){
    //zerar as medias e contagens
    for(int i=0; i<3;i++){
        resumo->medias[i]=0;
        resumo->contagem[i]=0;

        //Definir um extremo padrao para ser comparado depois
        for(int j=0; j<2; j++){
                resumo->extremos[0][j] = ensaio->amostras[0].rpm;
                resumo->extremos[1][j] = ensaio->amostras[0].temperatura;
                resumo->extremos[2][j] = ensaio->amostras[0].vibracao;
        }
    }

    for(int i=0; i<ensaio->quantidade; i++){
        //Soma dos resultados das amostras
        resumo->medias[0] = resumo->medias[0] + ensaio->amostras[i].rpm;
        resumo->medias[1] = resumo->medias[1] + ensaio->amostras[i].temperatura;
        resumo->medias[2] = resumo->medias[2] + ensaio->amostras[i].vibracao;

        //comparação das medidas para descobrir o mimino e maximo antingido
        if(resumo->extremos[0][0] < ensaio->amostras[i].rpm){
            resumo->extremos[0][0] = ensaio->amostras[i].rpm;
        } else if(resumo->extremos[0][1] > ensaio->amostras[i].rpm){
            resumo->extremos[0][1] = ensaio->amostras[i].rpm;
        }

        if(resumo->extremos[1][0] < ensaio->amostras[i].temperatura){
            resumo->extremos[1][0] = ensaio->amostras[i].temperatura;
        } else if(resumo->extremos[1][1] > ensaio->amostras[i].temperatura){
            resumo->extremos[1][0] = ensaio->amostras[i].vibracao;
        }

        if(resumo->extremos[2][0] < ensaio->amostras[i].vibracao){
            resumo->extremos[2][0] = ensaio->amostras[i].vibracao;
        } else if(resumo->extremos[2][1] > ensaio->amostras[i].vibracao){
            resumo->extremos[2][1] = ensaio->amostras[i].vibracao;
        }

    //media das  amostras
    for(int i=0; i<3; i++){
        resumo->medias[i] = resumo->medias[i]/ensaio->quantidade;
    }
    //contagem da classificação das amostras
    resumo->contagem[classificarAmostra(&ensaio->amostras[i], ensaio)]++;
    }
}
void mostrarResumo(const Ensaio *ensaio, const Resumo *resumo){

}
void listarAmostrasPorEstado(const Ensaio *ensaio, int estado){

}
int gerarRelatorio(const char *nomeArquivo, const Ensaio *ensaio, const Resumo *resumo){

}
void liberarEnsaio(Ensaio *ensaio){

}

int main(void) {
    Ensaio ensaio = {0};
    Resumo resumo = {0};

    /* TODO: ler o nome do arquivo, carregar os dados e calcular o resumo. */
    /* TODO: implementar o menu com switch. */
    /* TODO: liberar a memoria antes de encerrar. */


    (void)ensaio;
    (void)resumo;
    return 0;
}

/* Implemente aqui as funcoes declaradas acima. */
