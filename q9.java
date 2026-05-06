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

    public int compararCom(Data o) {
        if (ano != o.ano) return ano - o.ano;
        if (mes != o.mes) return mes - o.mes;
        return dia - o.dia;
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
    private String[] tipos;
    private Hora abertura, fechamento;
    private Data data;
    private boolean ativo;

    public int getId() { return id; }
    public String getNome() { return nome; }
    public Data getData() { return data; }

    public static Restaurante lerRestaurante(String linha) {
        String[] campos = linha.split(",");

        Restaurante r = new Restaurante();

        r.id = Integer.parseInt(campos[0]);
        r.nome = campos[1];
        r.cidade = campos[2];
        r.capacidade = Integer.parseInt(campos[3]);
        r.avaliacao = Double.parseDouble(campos[4]);

        r.tipos = campos[5].split(";");
        r.preco = campos[6].length();

        String[] h = campos[7].split("-");
        r.abertura = Hora.lerHora(h[0]);
        r.fechamento = Hora.lerHora(h[1]);

        r.data = Data.lerData(campos[8]);
        r.ativo = Boolean.parseBoolean(campos[9]);

        return r;
    }

    public String mostrar() {
        String tiposStr = String.join(",", tipos);
        String faixa = "$".repeat(preco);

        return String.format(
            "[%d ## %s ## %s ## %d ## %.1f ## [%s] ## %s ## %s-%s ## %s ## %b]",
            id, nome, cidade, capacidade, avaliacao,
            tiposStr, faixa,
            abertura.exibir(), fechamento.exibir(),
            data.exibir(), ativo
        );
    }
}

// ================= COLECAO =================
class Base {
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

    public Restaurante procurar(int id) {
        for (int i = 0; i < tamanho; i++) {
            if (dados[i].getId() == id)
                return dados[i];
        }
        return null;
    }
}

// ================= MAIN =================
public class q9 {

    static int comparacoes = 0;
    static int movimentacoes = 0;

    static int comparar(Restaurante a, Restaurante b) {
        comparacoes++;
        int c = a.getData().compararCom(b.getData());
        if (c != 0) return c;
        return a.getNome().compareTo(b.getNome());
    }

    static void trocar(Restaurante[] arr, int i, int j) {
        Restaurante temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
        movimentacoes += 3;
    }

    static void heapify(Restaurante[] arr, int n, int i) {
        int maior = i;
        int esq = 2*i + 1;
        int dir = 2*i + 2;

        if (esq < n && comparar(arr[esq], arr[maior]) > 0)
            maior = esq;

        if (dir < n && comparar(arr[dir], arr[maior]) > 0)
            maior = dir;

        if (maior != i) {
            trocar(arr, i, maior);
            heapify(arr, n, maior);
        }
    }

    static void ordenarHeap(Restaurante[] arr, int n) {
        for (int i = n/2 - 1; i >= 0; i--)
            heapify(arr, n, i);

        for (int i = n-1; i > 0; i--) {
            trocar(arr, 0, i);
            heapify(arr, i, 0);
        }
    }

    public static void main(String[] args) throws Exception {

        Scanner sc = new Scanner(System.in);

        Base base = new Base();
        base.carregar("/tmp/restaurantes.csv");

        Restaurante[] lista = new Restaurante[10000];
        int n = 0;

        int id;
        while ((id = sc.nextInt()) != -1) {
            Restaurante r = base.procurar(id);
            if (r != null) lista[n++] = r;
        }

        long inicio = System.currentTimeMillis();

        ordenarHeap(lista, n);

        long fim = System.currentTimeMillis();

        for (int i = 0; i < n; i++) {
            System.out.println(lista[i].mostrar());
        }

        double tempo = (fim - inicio) / 1000.0;

        BufferedWriter log = new BufferedWriter(new FileWriter("matricula_heapsort.txt"));
        log.write("123456\t" + comparacoes + "\t" + movimentacoes + "\t" + tempo);
        log.close();

        sc.close();
    }
}