#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    remover_quebra(texto);
    sscanf(texto, "%d-%d-%d", &d.ano, &d.mes, &d.dia);
    return d;
}

void imprimir_data(Data* d, char* saida) {
    sprintf(saida, "%02d/%02d/%04d", d->dia, d->mes, d->ano);
}

// ================= HORA =================
typedef struct {
    int hora, minuto;
} Hora;

Hora ler_hora(char* texto) {
    Hora h = {0,0};
    remover_quebra(texto);
    sscanf(texto, "%d:%d", &h.hora, &h.minuto);
    return h;
}

void imprimir_hora(Hora* h, char* saida) {
    sprintf(saida, "%02d:%02d", h->hora, h->minuto);
}

// ================= RESTAURANTE =================
typedef struct {
    int id, capacidade, faixa_preco;
    char nome[200], cidade[200];
    double avaliacao;

    char tipos_cozinha[20][100];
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

    char *campos[10];
    int idx = 0;

    char* token = strtok(copia, ",");
    while (token != NULL && idx < 10) {
        remover_quebra(token);
        campos[idx++] = token;
        token = strtok(NULL, ",");
    }

    if (idx < 10) {
        printf("ERRO parsing linha: %s\n", entrada);
        return r;
    }

    r->id = atoi(campos[0]);
    strcpy(r->nome, campos[1]);
    strcpy(r->cidade, campos[2]);
    r->capacidade = atoi(campos[3]);
    r->avaliacao = atof(campos[4]);

    r->qtd_tipos = 0;
    char aux[500];
    strcpy(aux, campos[5]);

    char* t = strtok(aux, ";");
    while (t != NULL) {
        strcpy(r->tipos_cozinha[r->qtd_tipos++], t);
        t = strtok(NULL, ";");
    }

    r->faixa_preco = strlen(campos[6]);

    char ab[10], fe[10];
    if (sscanf(campos[7], "%5[^-]-%5s", ab, fe) == 2) {
        r->abertura = ler_hora(ab);
        r->fechamento = ler_hora(fe);
    } else {
        r->abertura = ler_hora("00:00");
        r->fechamento = ler_hora("00:00");
    }

    r->data_abertura = ler_data(campos[8]);

    r->aberto = (strcmp(campos[9], "true") == 0);

    return r;
}

void imprimir_restaurante(Restaurante* r, char* saida) {
    char data[20], ab[10], fe[10];

    imprimir_data(&r->data_abertura, data);
    imprimir_hora(&r->abertura, ab);
    imprimir_hora(&r->fechamento, fe);

    char tipos[500] = "";
    for (int i = 0; i < r->qtd_tipos; i++) {
        strcat(tipos, r->tipos_cozinha[i]);
        if (i < r->qtd_tipos - 1) strcat(tipos, ",");
    }

    char preco[10] = "";
    for (int i = 0; i < r->faixa_preco; i++) {
        strcat(preco, "$");
    }

    sprintf(saida,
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
} ColecaoRestaurantes;

void carregar_csv(ColecaoRestaurantes* c, char* caminho) {
    FILE* arquivo = fopen(caminho, "r");

    char linha[1000];
    fgets(linha, sizeof(linha), arquivo);

    c->tamanho = 0;

    while (fgets(linha, sizeof(linha), arquivo)) {
        remover_quebra(linha);
        c->lista[c->tamanho++] = ler_restaurante(linha);
    }

    fclose(arquivo);
}

Restaurante* procurar_id(ColecaoRestaurantes* c, int codigo) {
    for (int i = 0; i < c->tamanho; i++) {
        if (c->lista[i]->id == codigo)
            return c->lista[i];
    }
    return NULL;
}

// ================= MAIN =================
int main() {
    ColecaoRestaurantes c;
    carregar_csv(&c, "/tmp/restaurantes.csv");

    int codigo;

    while (scanf("%d", &codigo) != EOF && codigo != -1) {
        Restaurante* r = procurar_id(&c, codigo);

        if (r != NULL) {
            char buffer[1000];
            imprimir_restaurante(r, buffer);
            printf("%s\n", buffer);
        }
    }

    return 0;
}