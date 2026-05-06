#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 10000

// ================= UTIL =================
void remover_quebra(char* str) {
    str[strcspn(str, "\r\n")] = 0;
}

// ================= DATA =================
typedef struct {
    int ano, mes, dia;
} Data;

Data ler_data(char* texto) {
    Data d = {0,0,0};
    sscanf(texto, "%d-%d-%d", &d.ano, &d.mes, &d.dia);
    return d;
}

// ================= HORA =================
typedef struct {
    int hora, minuto;
} Hora;

Hora ler_hora(char* texto) {
    Hora h = {0,0};
    sscanf(texto, "%d:%d", &h.hora, &h.minuto);
    return h;
}

// ================= RESTAURANTE =================
typedef struct {
    int id, capacidade, faixa;
    char nome[200], cidade[200];
    double avaliacao;

    char tipos[20][100];
    int qtd_tipos;

    Hora abertura, fechamento;
    Data data_abertura;

    int aberto;
} Restaurante;

Restaurante* ler_restaurante(char* entrada) {
    Restaurante* r = (Restaurante*) malloc(sizeof(Restaurante));

    char copia[1000];
    strcpy(copia, entrada);
    remover_quebra(copia);

    char* campos[10];
    int idx = 0;

    char* tok = strtok(copia, ",");
    while (tok != NULL && idx < 10) {
        campos[idx++] = tok;
        tok = strtok(NULL, ",");
    }

    if (idx < 10) return r;

    r->id = atoi(campos[0]);
    strcpy(r->nome, campos[1]);
    strcpy(r->cidade, campos[2]);
    r->capacidade = atoi(campos[3]);
    r->avaliacao = atof(campos[4]);

    r->qtd_tipos = 0;
    char aux[500];
    strcpy(aux, campos[5]);
    char* p = strtok(aux, ";");
    while (p != NULL) {
        strcpy(r->tipos[r->qtd_tipos++], p);
        p = strtok(NULL, ";");
    }

    r->faixa = strlen(campos[6]);

    char ab[10] = "00:00", fe[10] = "00:00";
    char* sep = strchr(campos[7], '-');
    if (sep != NULL) {
        *sep = '\0';
        strcpy(ab, campos[7]);
        strcpy(fe, sep + 1);
    }

    r->abertura = ler_hora(ab);
    r->fechamento = ler_hora(fe);

    r->data_abertura = ler_data(campos[8]);

    r->aberto = (strcmp(campos[9], "true") == 0);

    return r;
}

// ================= COLECAO =================
typedef struct {
    int tamanho;
    Restaurante* lista[MAX];
} Colecao;

void carregar_csv(Colecao* c, char* caminho) {
    FILE* arq = fopen(caminho, "r");

    char linha[1000];
    fgets(linha, sizeof(linha), arq);

    c->tamanho = 0;

    while (fgets(linha, sizeof(linha), arq)) {
        remover_quebra(linha);
        c->lista[c->tamanho++] = ler_restaurante(linha);
    }

    fclose(arq);
}

Restaurante* procurar_id(Colecao* c, int codigo) {
    for (int i = 0; i < c->tamanho; i++) {
        if (c->lista[i]->id == codigo)
            return c->lista[i];
    }
    return NULL;
}

// ================= SORT =================
void ordenar_selecao(Restaurante* arr[], int n, int* comparacoes) {
    for (int i = 0; i < n - 1; i++) {
        int menor = i;

        for (int j = i + 1; j < n; j++) {
            (*comparacoes)++;
            if (strcmp(arr[j]->nome, arr[menor]->nome) < 0)
                menor = j;
        }

        Restaurante* tmp = arr[i];
        arr[i] = arr[menor];
        arr[menor] = tmp;
    }
}

// ================= BUSCA =================
int busca_binaria(Restaurante* arr[], int n, char* chave, int* comparacoes) {
    int esq = 0, dir = n - 1;

    while (esq <= dir) {
        int meio = (esq + dir) / 2;

        (*comparacoes)++;
        int cmp = strcmp(arr[meio]->nome, chave);

        if (cmp == 0) return 1;
        else if (cmp < 0) esq = meio + 1;
        else dir = meio - 1;
    }

    return 0;
}

// ================= MAIN =================
int main() {
    Colecao c;
    carregar_csv(&c, "/tmp/restaurantes.csv");

    Restaurante* lista[MAX];
    int n = 0;

    int codigo;
    while (scanf("%d", &codigo) == 1 && codigo != -1) {
        Restaurante* r = procurar_id(&c, codigo);
        if (r != NULL)
            lista[n++] = r;
    }

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);

    int comparacoes = 0;
    clock_t inicio = clock();

    ordenar_selecao(lista, n, &comparacoes);

    char nome[200];

    while (fgets(nome, sizeof(nome), stdin)) {
        remover_quebra(nome);

        if (strcmp(nome, "FIM") == 0)
            break;

        if (busca_binaria(lista, n, nome, &comparacoes))
            printf("SIM\n");
        else
            printf("NAO\n");
    }

    clock_t fim = clock();
    double tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;

    FILE* log = fopen("matricula_binaria.txt", "w");
    fprintf(log, "123456\t%d\t%.6lf", comparacoes, tempo);
    fclose(log);

    return 0;
}