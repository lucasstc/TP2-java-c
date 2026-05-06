import java.io.*;
import java.util.*;

// ================= DATA =================
class Data {
    int ano, mes, dia;

    Data(int ano, int mes, int dia) {
        this.ano = ano;
        this.mes = mes;
        this.dia = dia;
    }

    static Data ler(String texto) {
        String[] partes = texto.split("-");
        return new Data(
            Integer.parseInt(partes[0]),
            Integer.parseInt(partes[1]),
            Integer.parseInt(partes[2])
        );
    }
}

// ================= HORA =================
class Hora {
    int hora, minuto;

    Hora(int h, int m) {
        this.hora = h;
        this.minuto = m;
    }

    static Hora ler(String texto) {
        String[] partes = texto.split(":");
        return new Hora(
            Integer.parseInt(partes[0]),
            Integer.parseInt(partes[1])
        );
    }
}

// ================= RESTAURANTE =================
class Restaurante {
    int id;
    String nome, cidade;
    int capacidade, faixa;
    double avaliacao;
    String[] tipos;
    Hora abertura, fechamento;
    Data data;
    boolean aberto;

    static Restaurante ler(String linha) {
        List<String> campos = new ArrayList<>();
        StringBuilder atual = new StringBuilder();
        int contador = 0;

        for (int i = 0; i < linha.length(); i++) {
            char c = linha.charAt(i);

            if (c == ',' && contador < 9) {
                campos.add(atual.toString());
                atual.setLength(0);
                contador++;
            } else {
                atual.append(c);
            }
        }
        campos.add(atual.toString());

        Restaurante r = new Restaurante();

        r.id = Integer.parseInt(campos.get(0));
        r.nome = campos.get(1);
        r.cidade = campos.get(2);
        r.capacidade = Integer.parseInt(campos.get(3));
        r.avaliacao = Double.parseDouble(campos.get(4));

        r.tipos = campos.get(5).split(";");
        r.faixa = campos.get(6).length();

        String[] horario = campos.get(7).split("-");
        r.abertura = Hora.ler(horario[0]);
        r.fechamento = Hora.ler(horario[1]);

        r.data = Data.ler(campos.get(8));
        r.aberto = Boolean.parseBoolean(campos.get(9));

        return r;
    }
}

// ================= COLECAO =================
class Colecao {
    Restaurante[] lista = new Restaurante[10000];
    int tamanho = 0;

    void carregar() throws Exception {
        BufferedReader leitor = new BufferedReader(new FileReader("/tmp/restaurantes.csv"));

        leitor.readLine();

        String linha;
        while ((linha = leitor.readLine()) != null) {
            lista[tamanho++] = Restaurante.ler(linha);
        }

        leitor.close();
    }

    Restaurante procurar(int codigo) {
        for (int i = 0; i < tamanho; i++) {
            if (lista[i].id == codigo)
                return lista[i];
        }
        return null;
    }
}

// ================= MAIN =================
public class q5 {

    static boolean verificar(Restaurante r) {
        return r.aberto;
    }

   public static void main(String[] args) throws Exception {

    Scanner sc = new Scanner(System.in);

    Colecao c = new Colecao();
c.carregar();

Restaurante[] lista = new Restaurante[10000];
int n = 0;

while (sc.hasNextInt()) {
    int id = sc.nextInt();
    if (id == -1) break;

    Restaurante r = c.procurar(id);
    if (r != null) lista[n++] = r;
}

    sc.nextLine(); // limpar buffer

    // 2ª parte: NOMES
    while (sc.hasNextLine()) {
        String nome = sc.nextLine();
        if (nome.equals("FIM")) break;

        boolean achou = false;

        for (int i = 0; i < n; i++) {
            if (lista[i].nome.equals(nome)) {
                achou = true;
                break;
            }
        }

        if (achou) System.out.println("SIM");
        else System.out.println("NAO");
    }

    sc.close();
}
}