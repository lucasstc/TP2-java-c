#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 10000

// ================= UTIL =================
void remover_quebra(char* str){
    str[strcspn(str,"\r\n")] = 0;
}

// ================= DATA =================
typedef struct{
    int ano,mes,dia;
} Data;

Data ler_data(char* texto){
    Data d={0,0,0};
    sscanf(texto,"%d-%d-%d",&d.ano,&d.mes,&d.dia);
    return d;
}

void imprimir_data(Data* d, char* saida){
    sprintf(saida,"%02d/%02d/%04d",d->dia,d->mes,d->ano);
}

// ================= HORA =================
typedef struct{
    int h,m;
} Hora;

Hora ler_hora(char* texto){
    Hora h={0,0};
    sscanf(texto,"%d:%d",&h.h,&h.m);
    return h;
}

void imprimir_hora(Hora* h,char* saida){
    sprintf(saida,"%02d:%02d",h->h,h->m);
}

// ================= RESTAURANTE =================
typedef struct{
    int id,capacidade,faixa;
    char nome[200],cidade[200];
    double avaliacao;

    char tipos[20][100];
    int qtd_tipos;

    Hora abertura,fechamento;
    Data data_abertura;
    int aberto;
} Restaurante;

Restaurante* ler_restaurante(char* entrada){
    Restaurante* r = malloc(sizeof(Restaurante));

    char copia[1000];
    strcpy(copia,entrada);
    remover_quebra(copia);

    char* campos[10];
    int idx=0;

    char* tok=strtok(copia,",");
    while(tok && idx<10){
        campos[idx++]=tok;
        tok=strtok(NULL,",");
    }

    r->id=atoi(campos[0]);
    strcpy(r->nome,campos[1]);
    strcpy(r->cidade,campos[2]);
    r->capacidade=atoi(campos[3]);
    r->avaliacao=atof(campos[4]);

    r->qtd_tipos=0;
    char aux[500];
    strcpy(aux,campos[5]);
    char* p=strtok(aux,";");
    while(p){
        strcpy(r->tipos[r->qtd_tipos++],p);
        p=strtok(NULL,";");
    }

    r->faixa=strlen(campos[6]);

    char ab[10]="00:00",fe[10]="00:00";
    char* sep=strchr(campos[7],'-');
    if(sep){
        *sep='\0';
        strcpy(ab,campos[7]);
        strcpy(fe,sep+1);
    }

    r->abertura=ler_hora(ab);
    r->fechamento=ler_hora(fe);
    r->data_abertura=ler_data(campos[8]);
    r->aberto=strcmp(campos[9],"true")==0;

    return r;
}

void imprimir_restaurante(Restaurante* r, char* saida){
    char data[20],ab[10],fe[10];

    imprimir_data(&r->data_abertura,data);
    imprimir_hora(&r->abertura,ab);
    imprimir_hora(&r->fechamento,fe);

    char tipos[500]="";
    for(int i=0;i<r->qtd_tipos;i++){
        strcat(tipos,r->tipos[i]);
        if(i<r->qtd_tipos-1) strcat(tipos,",");
    }

    char preco[10]="";
    for(int i=0;i<r->faixa;i++) strcat(preco,"$");

    sprintf(saida,
    "[%d ## %s ## %s ## %d ## %.1f ## [%s] ## %s ## %s-%s ## %s ## %s]",
    r->id,r->nome,r->cidade,r->capacidade,r->avaliacao,
    tipos,preco,ab,fe,data,
    r->aberto?"true":"false");
}

// ================= COLECAO =================
typedef struct{
    Restaurante* lista[MAX];
    int tamanho;
} Colecao;

void carregar_csv(Colecao* c){
    FILE* arq=fopen("/tmp/restaurantes.csv","r");

    char linha[1000];
    fgets(linha,1000,arq);

    c->tamanho=0;

    while(fgets(linha,1000,arq)){
        remover_quebra(linha);
        c->lista[c->tamanho++]=ler_restaurante(linha);
    }

    fclose(arq);
}

Restaurante* buscar_id(Colecao* c,int codigo){
    for(int i=0;i<c->tamanho;i++)
        if(c->lista[i]->id==codigo)
            return c->lista[i];
    return NULL;
}

// ================= SELECTION SORT =================
int comparacoes=0,movimentacoes=0;

void trocar(Restaurante** a, Restaurante** b){
    Restaurante* temp=*a;
    *a=*b;
    *b=temp;
    movimentacoes+=3;
}

void ordenar_selecao(Restaurante* arr[], int n){
    for(int i=0;i<n-1;i++){
        int menor=i;

        for(int j=i+1;j<n;j++){
            comparacoes++;
            if(strcmp(arr[j]->nome,arr[menor]->nome)<0){
                menor=j;
            }
        }

        if(menor!=i){
            trocar(&arr[i],&arr[menor]);
        }
    }
}

// ================= MAIN =================
int main(){
    Colecao c;
    carregar_csv(&c);

    Restaurante* lista[MAX];
    int n=0;

    int codigo;
    while(scanf("%d",&codigo)==1 && codigo!=-1){
        lista[n++]=buscar_id(&c,codigo);
    }

    clock_t inicio=clock();

    ordenar_selecao(lista,n);

    clock_t fim=clock();

    for(int i=0;i<n;i++){
        char buffer[1000];
        imprimir_restaurante(lista[i],buffer);
        printf("%s\n",buffer);
    }

    double tempo=(double)(fim-inicio)/CLOCKS_PER_SEC;

    FILE* log=fopen("matricula_selecao.txt","w");
    fprintf(log,"123456\t%d\t%d\t%.6lf",comparacoes,movimentacoes,tempo);
    fclose(log);

    return 0;
}