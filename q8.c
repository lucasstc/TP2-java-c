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

void exibir_data(Data* d, char* buffer) {
    sprintf(buffer, "%02d/%02d/%04d", d->dia, d->mes, d->ano);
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

void exibir_hora(Hora* h, char* buffer) {
    sprintf(buffer, "%02d:%02d", h->hora, h->minuto);
}

// ================= RESTAURANTE =================
typedef struct {
    int id, capacidade, preco;
    char nome[200], cidade[200];
    double avaliacao;

    char tipos[20][100];
    int qtd;

    Hora abertura, fechamento;
    Data data;
    int ativo;
} Restaurante;

Restaurante* ler_restaurante(char* linha_original) {
    Restaurante* r = malloc(sizeof(Restaurante));

    char linha[1000];
    strcpy(linha, linha_original);
    remover_quebra(linha);

    char* campos[10];
    int idx = 0;

    char* tok = strtok(linha, ",");
    while (tok && idx < 10) {
        campos[idx++] = tok;
        tok = strtok(NULL, ",");
    }

    r->id = atoi(campos[0]);
    strcpy(r->nome, campos[1]);
    strcpy(r->cidade, campos[2]);
    r->capacidade = atoi(campos[3]);
    r->avaliacao = atof(campos[4]);

    r->qtd = 0;
    char aux[500];
    strcpy(aux, campos[5]);
    char* p = strtok(aux, ";");
    while (p) {
        strcpy(r->tipos[r->qtd++], p);
        p = strtok(NULL, ";");
    }

    r->preco = strlen(campos[6]);

    char ab[10] = "00:00", fe[10] = "00:00";
    char* sep = strchr(campos[7], '-');
    if (sep) {
        *sep = '\0';
        strcpy(ab, campos[7]);
        strcpy(fe, sep + 1);
    }

    r->abertura = ler_hora(ab);
    r->fechamento = ler_hora(fe);
    r->data = ler_data(campos[8]);
    r->ativo = strcmp(campos[9], "true") == 0;

    return r;
}

void exibir_restaurante(Restaurante* r, char* buffer) {
    char data[20], ab[10], fe[10];

    exibir_data(&r->data, data);
    exibir_hora(&r->abertura, ab);
    exibir_hora(&r->fechamento, fe);

    char tipos[500] = "";
    for (int i = 0; i < r->qtd; i++) {
        strcat(tipos, r->tipos[i]);
        if (i < r->qtd - 1) strcat(tipos, ",");
    }

    char preco[10] = "";
    for (int i = 0; i < r->preco; i++) strcat(preco, "$");

    sprintf(buffer,
        "[%d ## %s ## %s ## %d ## %.1f ## [%s] ## %s ## %s-%s ## %s ## %s]",
        r->id, r->nome, r->cidade, r->capacidade, r->avaliacao,
        tipos, preco, ab, fe, data,
        r->ativo ? "true" : "false");
}

// ================= COLECAO =================
typedef struct {
    int tamanho;
    Restaurante* lista[MAX];
} Base;

void carregar_csv(Base* b) {
    FILE* arq = fopen("/tmp/restaurantes.csv", "r");

    char linha[1000];
    fgets(linha, 1000, arq);

    b->tamanho = 0;

    while (fgets(linha, 1000, arq)) {
        remover_quebra(linha);
        b->lista[b->tamanho++] = ler_restaurante(linha);
    }

    fclose(arq);
}

Restaurante* procurar_id(Base* b, int id) {
    for (int i = 0; i < b->tamanho; i++)
        if (b->lista[i]->id == id)
            return b->lista[i];
    return NULL;
}

// ================= QUICKSORT =================
int comparacoes = 0, movimentacoes = 0;

int comparar(Restaurante* a, Restaurante* b) {
    comparacoes++;
    if (a->avaliacao < b->avaliacao) return -1;
    if (a->avaliacao > b->avaliacao) return 1;
    return strcmp(a->nome, b->nome);
}

void trocar(Restaurante** a, Restaurante** b) {
    Restaurante* tmp = *a;
    *a = *b;
    *b = tmp;
    movimentacoes += 3;
}

void ordenar_quick(Restaurante* arr[], int esq, int dir) {
    int i = esq, j = dir;
    Restaurante* pivo = arr[(esq + dir) / 2];

    while (i <= j) {
        while (comparar(arr[i], pivo) < 0) i++;
        while (comparar(arr[j], pivo) > 0) j--;

        if (i <= j) {
            trocar(&arr[i], &arr[j]);
            i++; j--;
        }
    }

    if (esq < j) ordenar_quick(arr, esq, j);
    if (i < dir) ordenar_quick(arr, i, dir);
}

// ================= MAIN =================
int main() {
    Base base;
    carregar_csv(&base);

    Restaurante* lista[MAX];
    int n = 0;

    int codigo;
    while (scanf("%d", &codigo) == 1 && codigo != -1) {
        Restaurante* r = procurar_id(&base, codigo);
        if (r) lista[n++] = r;
    }

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);

    clock_t inicio = clock();

    ordenar_quick(lista, 0, n - 1);

    clock_t fim = clock();

    for (int i = 0; i < n; i++) {
        char buffer[1000];
        exibir_restaurante(lista[i], buffer);
        printf("%s\n", buffer);
    }

    double tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;

    FILE* log = fopen("matricula_quicksort.txt", "w");
    fprintf(log, "123456\t%d\t%d\t%.6lf", comparacoes, movimentacoes, tempo);
    fclose(log);

    return 0;
}