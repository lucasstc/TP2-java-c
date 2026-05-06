import java.io.*;
import java.util.*;

// ================= DATA =================
class Data {
    private int ano, mes, dia;

    public Data(int a, int m, int d) {
        ano = a; mes = m; dia = d;
    }

    public static Data lerData(String s) {
        String[] partes = s.split("-");
        return new Data(
            Integer.parseInt(partes[0]),
            Integer.parseInt(partes[1]),
            Integer.parseInt(partes[2])
        );
    }

    public String exibir() {
        return String.format("%02d/%02d/%04d", dia, mes, ano);
    }
}

// ================= HORA =================
class Hora {
    private int h, m;

    public Hora(int h, int m) {
        this.h = h; this.m = m;
    }

    public static Hora lerHora(String s) {
        String[] partes = s.split(":");
        return new Hora(
            Integer.parseInt(partes[0]),
            Integer.parseInt(partes[1])
        );
    }

    public String exibir() {
        return String.format("%02d:%02d", h, m);
    }
}

// ================= RESTAURANTE =================
class Restaurante {
    private int id, capacidade, preco;
    private String nome, cidade;
    private double avaliacao;
    private String[] categorias;
    private Hora abertura, fechamento;
    private Data data;
    private boolean ativo;

    public int getId() { return id; }
    public String getNome() { return nome; }
    public String getCidade() { return cidade; }

    public static Restaurante lerRestaurante(String linha) {
        String[] campos = linha.split(",");

        Restaurante r = new Restaurante();

        r.id = Integer.parseInt(campos[0]);
        r.nome = campos[1];
        r.cidade = campos[2];
        r.capacidade = Integer.parseInt(campos[3]);
        r.avaliacao = Double.parseDouble(campos[4]);

        r.categorias = campos[5].split(";");
        r.preco = campos[6].length();

        String[] h = campos[7].split("-");
        r.abertura = Hora.lerHora(h[0]);
        r.fechamento = Hora.lerHora(h[1]);

        r.data = Data.lerData(campos[8]);
        r.ativo = Boolean.parseBoolean(campos[9]);

        return r;
    }

    public String mostrar() {
        String tipos = String.join(",", categorias);
        String faixa = "$".repeat(preco);

        return String.format(
            "[%d ## %s ## %s ## %d ## %.1f ## [%s] ## %s ## %s-%s ## %s ## %b]",
            id, nome, cidade, capacidade, avaliacao,
            tipos, faixa,
            abertura.exibir(), fechamento.exibir(),
            data.exibir(), ativo
        );
    }
}

// ================= COLECAO =================
class BaseRestaurantes {
    private Restaurante[] dados;
    private int tamanho;

    public void carregar(String caminho) throws Exception {
        BufferedReader br = new BufferedReader(new FileReader(caminho));

        dados = new Restaurante[10000];
        tamanho = 0;

        br.readLine();

        String linha;
        while ((linha = br.readLine()) != null) {
            dados[tamanho++] = Restaurante.lerRestaurante(linha);
        }

        br.close();
    }

    public Restaurante procurar(int codigo) {
        for (int i = 0; i < tamanho; i++) {
            if (dados[i].getId() == codigo)
                return dados[i];
        }
        return null;
    }
}

// ================= MAIN =================
public class q7 {

    static int comparacoes = 0;
    static int movimentacoes = 0;

    static int comparar(Restaurante a, Restaurante b) {
        comparacoes++;
        int c = a.getCidade().compareTo(b.getCidade());
        if (c != 0) return c;
        return a.getNome().compareTo(b.getNome());
    }

    static void intercalar(Restaurante[] arr, int esq, int meio, int dir) {
        int n1 = meio - esq + 1;
        int n2 = dir - meio;

        Restaurante[] A = new Restaurante[n1];
        Restaurante[] B = new Restaurante[n2];

        for (int i = 0; i < n1; i++) A[i] = arr[esq + i];
        for (int j = 0; j < n2; j++) B[j] = arr[meio + 1 + j];

        int i = 0, j = 0, k = esq;

        while (i < n1 && j < n2) {
            if (comparar(A[i], B[j]) <= 0)
                arr[k++] = A[i++];
            else
                arr[k++] = B[j++];
            movimentacoes++;
        }

        while (i < n1) {
            arr[k++] = A[i++];
            movimentacoes++;
        }

        while (j < n2) {
            arr[k++] = B[j++];
            movimentacoes++;
        }
    }

    static void ordenarMerge(Restaurante[] arr, int esq, int dir) {
        if (esq < dir) {
            int meio = (esq + dir) / 2;
            ordenarMerge(arr, esq, meio);
            ordenarMerge(arr, meio + 1, dir);
            intercalar(arr, esq, meio, dir);
        }
    }

    public static void main(String[] args) throws Exception {

        Scanner sc = new Scanner(System.in);

        BaseRestaurantes base = new BaseRestaurantes();
        base.carregar("/tmp/restaurantes.csv");

        Restaurante[] lista = new Restaurante[10000];
        int n = 0;

        int codigo;
        while ((codigo = sc.nextInt()) != -1) {
            Restaurante r = base.procurar(codigo);
            if (r != null) lista[n++] = r;
        }

        long inicio = System.currentTimeMillis();

        ordenarMerge(lista, 0, n - 1);

        long fim = System.currentTimeMillis();

        for (int i = 0; i < n; i++) {
            System.out.println(lista[i].mostrar());
        }

        double tempo = (fim - inicio) / 1000.0;

        BufferedWriter log = new BufferedWriter(new FileWriter("matricula_mergesort.txt"));
        log.write("123456\t" + comparacoes + "\t" + movimentacoes + "\t" + tempo);
        log.close();

        sc.close();
    }
}