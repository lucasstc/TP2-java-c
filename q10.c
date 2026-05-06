#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 10000

// ================= UTIL =================
void limparTexto(char* str) {
    str[strcspn(str, "\r\n")] = 0;
}

// ================= DATA =================
typedef struct {
    int ano, mes, dia;
} Data;

Data lerData(char* str) {
    Data d = {0,0,0};
    sscanf(str, "%d-%d-%d", &d.ano, &d.mes, &d.dia);
    return d;
}

void imprimirData(Data* d, char* out) {
    sprintf(out, "%02d/%02d/%04d", d->dia, d->mes, d->ano);
}

// ================= HORA =================
typedef struct {
    int hora, minuto;
} Hora;

Hora lerHora(char* str) {
    Hora h = {0,0};
    sscanf(str, "%d:%d", &h.hora, &h.minuto);
    return h;
}

void imprimirHora(Hora* h, char* out) {
    sprintf(out, "%02d:%02d", h->hora, h->minuto);
}

// ================= RESTAURANTE =================
typedef struct {
    int id, capacidade, faixaPreco;
    char nome[200], cidade[200];
    double avaliacao;

    char tipos[20][100];
    int qtdTipos;

    Hora abertura, fechamento;
    Data data;

    int aberto;
} Restaurante;

Restaurante* criarRestaurante(char* linhaEntrada) {
    Restaurante* r = malloc(sizeof(Restaurante));

    char buffer[1000];
    strcpy(buffer, linhaEntrada);
    limparTexto(buffer);

    char* campos[10];
    int idx = 0;

    char* token = strtok(buffer, ",");
    while (token && idx < 10) {
        campos[idx++] = token;
        token = strtok(NULL, ",");
    }

    r->id = atoi(campos[0]);
    strcpy(r->nome, campos[1]);
    strcpy(r->cidade, campos[2]);
    r->capacidade = atoi(campos[3]);
    r->avaliacao = atof(campos[4]);

    r->qtdTipos = 0;
    char aux[500];
    strcpy(aux, campos[5]);

    char* t = strtok(aux, ";");
    while (t) {
        strcpy(r->tipos[r->qtdTipos++], t);
        t = strtok(NULL, ";");
    }

    r->faixaPreco = strlen(campos[6]);

    char abertura[10] = "00:00", fechamento[10] = "00:00";
    char* sep = strchr(campos[7], '-');

    if (sep) {
        *sep = '\0';
        strcpy(abertura, campos[7]);
        strcpy(fechamento, sep + 1);
    }

    r->abertura = lerHora(abertura);
    r->fechamento = lerHora(fechamento);
    r->data = lerData(campos[8]);
    r->aberto = strcmp(campos[9], "true") == 0;

    return r;
}

void imprimirRestaurante(Restaurante* r, char* out) {
    char data[20], ab[10], fe[10];

    imprimirData(&r->data, data);
    imprimirHora(&r->abertura, ab);
    imprimirHora(&r->fechamento, fe);

    char tipos[500] = "";
    for (int i = 0; i < r->qtdTipos; i++) {
        strcat(tipos, r->tipos[i]);
        if (i < r->qtdTipos - 1) strcat(tipos, ",");
    }

    char preco[10] = "";
    for (int i = 0; i < r->faixaPreco; i++) {
        strcat(preco, "$");
    }

    sprintf(out,
        "[%d ## %s ## %s ## %d ## %.1f ## [%s] ## %s ## %s-%s ## %s ## %s]",
        r->id, r->nome, r->cidade, r->capacidade, r->avaliacao,
        tipos, preco, ab, fe, data,
        r->aberto ? "true" : "false"
    );
}

// ================= COLECAO =================
typedef struct {
    int tamanho;
    Restaurante* lista[MAX];
} Colecao;

void carregarCSV(Colecao* c) {
    FILE* f = fopen("/tmp/restaurantes.csv", "r");

    char linha[1000];
    fgets(linha, 1000, f);

    c->tamanho = 0;

    while (fgets(linha, 1000, f)) {
        limparTexto(linha);
        c->lista[c->tamanho++] = criarRestaurante(linha);
    }

    fclose(f);
}

Restaurante* procurar(Colecao* c, int id) {
    for (int i = 0; i < c->tamanho; i++) {
        if (c->lista[i]->id == id)
            return c->lista[i];
    }
    return NULL;
}

// ================= COUNTING SORT =================
void countingSort(Restaurante* vet[], int n, int* mov) {
    int maior = vet[0]->capacidade;

    for (int i = 1; i < n; i++) {
        if (vet[i]->capacidade > maior)
            maior = vet[i]->capacidade;
    }

    int* cont = calloc(maior + 1, sizeof(int));
    Restaurante** saida = malloc(n * sizeof(Restaurante*));

    for (int i = 0; i < n; i++)
        cont[vet[i]->capacidade]++;

    for (int i = 1; i <= maior; i++)
        cont[i] += cont[i - 1];

    for (int i = n - 1; i >= 0; i--) {
        saida[cont[vet[i]->capacidade] - 1] = vet[i];
        cont[vet[i]->capacidade]--;
        (*mov)++;
    }

    for (int i = 0; i < n; i++) {
        vet[i] = saida[i];
        (*mov)++;
    }

    free(cont);
    free(saida);
}

// ================= MAIN =================
int main() {
    Colecao c;
    carregarCSV(&c);

    Restaurante* lista[MAX];
    int n = 0;

    int id;
    while (scanf("%d", &id) == 1 && id != -1) {
        Restaurante* r = procurar(&c, id);
        if (r) lista[n++] = r;
    }

    int lixo;
    while ((lixo = getchar()) != '\n' && lixo != EOF);

    int comp = 0;
    int mov = 0;

    clock_t inicio = clock();

    countingSort(lista, n, &mov);

    clock_t fim = clock();

    for (int i = 0; i < n; i++) {
        char buffer[1000];
        imprimirRestaurante(lista[i], buffer);
        printf("%s\n", buffer);
    }

    double tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;

    FILE* log = fopen("matricula_countingsort.txt", "w");
    fprintf(log, "123456\t%d\t%d\t%.6lf", comp, mov, tempo);
    fclose(log);

    return 0;
}