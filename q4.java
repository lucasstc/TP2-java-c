import java.io.*;
import java.util.*;

// ================= DATA =================
class Dt {
    int a, m, d;

    Dt(int a, int m, int d) {
        this.a = a; this.m = m; this.d = d;
    }

    static Dt ler(String s) {
        String[] p = s.split("-");
        return new Dt(
            Integer.parseInt(p[0]),
            Integer.parseInt(p[1]),
            Integer.parseInt(p[2])
        );
    }

    String toStr() {
        return String.format("%02d/%02d/%04d", d, m, a);
    }
}

// ================= HORA =================
class Hr {
    int h, min;

    Hr(int h, int min) {
        this.h = h; this.min = min;
    }

    static Hr ler(String s) {
        String[] p = s.split(":");
        return new Hr(
            Integer.parseInt(p[0]),
            Integer.parseInt(p[1])
        );
    }

    String toStr() {
        return String.format("%02d:%02d", h, min);
    }
}

// ================= REST =================
class Rest {
    int id, cap, preco;
    String nome, cidade;
    double nota;
    String[] tipos;
    Hr ab, fe;
    Dt data;
    boolean aberto;

    static Rest ler(String s) {

        List<String> campos = new ArrayList<>();
        StringBuilder atual = new StringBuilder();
        int count = 0;

        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);

            if (c == ',' && count < 9) {
                campos.add(atual.toString());
                atual.setLength(0);
                count++;
            } else {
                atual.append(c);
            }
        }
        campos.add(atual.toString());

        Rest r = new Rest();

        r.id = Integer.parseInt(campos.get(0));
        r.nome = campos.get(1);
        r.cidade = campos.get(2);
        r.cap = Integer.parseInt(campos.get(3));
        r.nota = Double.parseDouble(campos.get(4));

        r.tipos = campos.get(5).split(";");
        r.preco = campos.get(6).length();

        String[] h = campos.get(7).split("-");
        r.ab = Hr.ler(h[0]);
        r.fe = Hr.ler(h[1]);

        r.data = Dt.ler(campos.get(8));
        r.aberto = Boolean.parseBoolean(campos.get(9));

        return r;
    }

    String exibir() {
        String tiposStr = String.join(",", tipos);
        String precoStr = "$".repeat(preco);

        return String.format(
            "[%d ## %s ## %s ## %d ## %.1f ## [%s] ## %s ## %s-%s ## %s ## %b]",
            id, nome, cidade, cap, nota,
            tiposStr, precoStr,
            ab.toStr(), fe.toStr(),
            data.toStr(), aberto
        );
    }
}

// ================= BASE =================
class Base {
    Rest[] arr;
    int n;

    void carregar() throws Exception {
        BufferedReader br = new BufferedReader(new FileReader("/tmp/restaurantes.csv"));

        arr = new Rest[10000];
        n = 0;

        br.readLine();

        String linha;
        while ((linha = br.readLine()) != null) {
            arr[n++] = Rest.ler(linha);
        }

        br.close();
    }

    Rest procurar(int id) {
        for (int i = 0; i < n; i++) {
            if (arr[i].id == id)
                return arr[i];
        }
        return null;
    }
}

// ================= MAIN =================
public class q4 {

    static int comp = 0;
    static int mov = 0;

    static int cmp(Rest a, Rest b) {
        comp++;
        return a.nome.compareTo(b.nome);
    }

    static void insertion(Rest[] v, int n) {
        for (int i = 1; i < n; i++) {
            Rest chave = v[i];
            int j = i - 1;

            while (j >= 0 && cmp(v[j], chave) > 0) {
                v[j + 1] = v[j];
                j--;
                mov++;
            }

            v[j + 1] = chave;
            mov++;
        }
    }

    public static void main(String[] args) throws Exception {

        Scanner sc = new Scanner(System.in);

        Base base = new Base();
        base.carregar();

        Rest[] lista = new Rest[10000];
        int n = 0;

        int id;
        while (sc.hasNextInt()) {
            id = sc.nextInt();
            if (id == -1) break;

            Rest r = base.procurar(id);
            if (r != null) lista[n++] = r;
        }

        long ini = System.currentTimeMillis();

        insertion(lista, n);

        long fim = System.currentTimeMillis();

        for (int i = 0; i < n; i++) {
            System.out.println(lista[i].exibir());
        }

        double tempo = (fim - ini) / 1000.0;

        BufferedWriter log = new BufferedWriter(new FileWriter("matricula_insertion.txt"));
        log.write("123456\t" + comp + "\t" + mov + "\t" + tempo);
        log.close();

        sc.close();
    }
}