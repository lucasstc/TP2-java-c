#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10000

// ================= UTIL =================
void limparTexto(char* str){
    str[strcspn(str,"\r\n")] = 0;
}

// ================= DATA =================
typedef struct{
    int ano, mes, dia;
} Data;

Data lerData(char* str){
    Data d = {0,0,0};
    sscanf(str,"%d-%d-%d",&d.ano,&d.mes,&d.dia);
    return d;
}

// ================= HORA =================
typedef struct{
    int hora, min;
} Hora;

Hora lerHora(char* str){
    Hora h = {0,0};
    sscanf(str,"%d:%d",&h.hora,&h.min);
    return h;
}

// ================= RESTAURANTE =================
typedef struct{
    int id, capacidade, preco;
    char nome[200], cidade[200];
    double avaliacao;

    char tipos[20][100];
    int qtdTipos;

    Hora abertura, fechamento;
    Data data;
    int aberto;
} Restaurante;

Restaurante* criar(char* entrada){
    Restaurante* r = malloc(sizeof(Restaurante));

    char linha[1000];
    strcpy(linha,entrada);
    limparTexto(linha);

    char* campos[10];
    int i = 0;

    char* tok = strtok(linha,",");
    while(tok && i < 10){
        campos[i++] = tok;
        tok = strtok(NULL,",");
    }

    r->id = atoi(campos[0]);
    strcpy(r->nome,campos[1]);
    strcpy(r->cidade,campos[2]);
    r->capacidade = atoi(campos[3]);
    r->avaliacao = atof(campos[4]);

    r->qtdTipos = 0;
    char aux[500];
    strcpy(aux,campos[5]);

    char* t = strtok(aux,";");
    while(t){
        strcpy(r->tipos[r->qtdTipos++],t);
        t = strtok(NULL,";");
    }

    r->preco = strlen(campos[6]);

    char ab[10]="00:00", fe[10]="00:00";
    char* sep = strchr(campos[7],'-');

    if(sep){
        *sep = '\0';
        strcpy(ab,campos[7]);
        strcpy(fe,sep+1);
    }

    r->abertura = lerHora(ab);
    r->fechamento = lerHora(fe);
    r->data = lerData(campos[8]);
    r->aberto = strcmp(campos[9],"true")==0;

    return r;
}

// ================= COLECAO =================
typedef struct{
    Restaurante* lista[MAX];
    int tamanho;
} Colecao;

void carregar(Colecao* c){
    FILE* f = fopen("/tmp/restaurantes.csv","r");

    char linha[1000];
    fgets(linha,1000,f);

    c->tamanho = 0;

    while(fgets(linha,1000,f)){
        limparTexto(linha);
        c->lista[c->tamanho++] = criar(linha);
    }

    fclose(f);
}

Restaurante* procurar(Colecao* c,int id){
    for(int i=0;i<c->tamanho;i++)
        if(c->lista[i]->id == id)
            return c->lista[i];
    return NULL;
}

// ================= PILHA =================
typedef struct{
    Restaurante* vet[MAX];
    int topo;
} Pilha;

void iniciar(Pilha* p){
    p->topo = 0;
}

void empilhar(Pilha* p, Restaurante* r){
    p->vet[p->topo++] = r;
}

Restaurante* desempilhar(Pilha* p){
    return p->vet[--p->topo];
}

void imprimir(Pilha* p){
    for(int i = p->topo-1; i >= 0; i--){
        Restaurante* r = p->vet[i];

        char tipos[500]="";
        for(int j=0;j<r->qtdTipos;j++){
            strcat(tipos,r->tipos[j]);
            if(j < r->qtdTipos-1) strcat(tipos,",");
        }

        char preco[10]="";
        for(int j=0;j<r->preco;j++) strcat(preco,"$");

        printf("[%d ## %s ## %s ## %d ## %.1f ## [%s] ## %s ## %02d:%02d-%02d:%02d ## %02d/%02d/%04d ## %s]\n",
            r->id,r->nome,r->cidade,r->capacidade,r->avaliacao,
            tipos,preco,
            r->abertura.hora,r->abertura.min,r->fechamento.hora,r->fechamento.min,
            r->data.dia,r->data.mes,r->data.ano,
            r->aberto?"true":"false");
    }
}

// ================= MAIN =================
int main(){
    Colecao c;
    carregar(&c);

    Pilha pilha;
    iniciar(&pilha);

    int id;

    // PARTE 1
    while(scanf("%d",&id)==1 && id!=-1){
        empilhar(&pilha, procurar(&c,id));
    }

    int lixo;
    while((lixo=getchar())!='\n' && lixo!=EOF);

    // PARTE 2
    int n;
    scanf("%d",&n);

    for(int i=0;i<n;i++){
        char cmd[5];
        scanf("%s",cmd);

        if(strcmp(cmd,"I")==0){
            int x;
            scanf("%d",&x);
            empilhar(&pilha, procurar(&c,x));
        }
        else if(strcmp(cmd,"R")==0){
            Restaurante* r = desempilhar(&pilha);
            printf("(R)%s\n", r->nome);
        }
    }

    imprimir(&pilha);

    return 0;
}