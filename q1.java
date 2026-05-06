import java.io.*;
import java.util.Scanner;

public class q1 {
    public static void main(String[] args) throws Exception {

        Scanner entrada = new Scanner(System.in);

        ColecaoRestaurantes colecao = ColecaoRestaurantes.lerCsv();

        int codigo;
        while ((codigo = entrada.nextInt()) != -1) {
            Restaurante res = colecao.buscarPorId(codigo);
            if (res != null) {
                System.out.println(res.formatar());
            }
        }

        entrada.close();
    }
}

class Data {
    private int ano, mes, dia;

    public Data(int ano, int mes, int dia) {
        this.ano = ano;
        this.mes = mes;
        this.dia = dia;
    }

    public static Data parseData(String texto) {
        String[] partes = texto.split("-");
        return new Data(
            Integer.parseInt(partes[0]),
            Integer.parseInt(partes[1]),
            Integer.parseInt(partes[2])
        );
    }

    public String formatar() {
        return String.format("%02d/%02d/%04d", dia, mes, ano);
    }

    public int getAno() { return ano; }
}

class Hora {
    private int hora, minuto;

    public Hora(int hora, int minuto) {
        this.hora = hora;
        this.minuto = minuto;
    }

    public static Hora parseHora(String texto) {
        String[] partes = texto.split(":");
        return new Hora(
            Integer.parseInt(partes[0]),
            Integer.parseInt(partes[1])
        );
    }

    public String formatar() {
        return String.format("%02d:%02d", hora, minuto);
    }
}

class Restaurante {
    private int id, capacidade, faixaPreco;
    private String nome, cidade;
    private double avaliacao;
    private String[] tiposCozinha;
    private Hora abertura, fechamento;
    private Data dataAbertura;
    private boolean aberto;

    public int getId() { return id; }

    public static Restaurante parseRestaurante(String linha) {
        String[] campos = linha.split(",");

        Restaurante r = new Restaurante();

        r.id = Integer.parseInt(campos[0]);
        r.nome = campos[1];
        r.cidade = campos[2];
        r.capacidade = Integer.parseInt(campos[3]);
        r.avaliacao = Double.parseDouble(campos[4]);

        r.tiposCozinha = campos[5].split(";");

        r.faixaPreco = campos[6].length();

        String[] horario = campos[7].split("-");
        r.abertura = Hora.parseHora(horario[0]);
        r.fechamento = Hora.parseHora(horario[1]);

        r.dataAbertura = Data.parseData(campos[8]);

        r.aberto = Boolean.parseBoolean(campos[9]);

        return r;
    }

    public String formatar() {
        String tipos = "";
        for (int i = 0; i < tiposCozinha.length; i++) {
            tipos += tiposCozinha[i];
            if (i < tiposCozinha.length - 1) tipos += ",";
        }

        String preco = "";
        for (int i = 0; i < faixaPreco; i++) preco += "$";

        return String.format(
            "[%d ## %s ## %s ## %d ## %.1f ## [%s] ## %s ## %s-%s ## %s ## %b]",
            id, nome, cidade, capacidade, avaliacao,
            tipos, preco,
            abertura.formatar(),
            fechamento.formatar(),
            dataAbertura.formatar(),
            aberto
        );
    }
}

class ColecaoRestaurantes {
    private int tamanho;
    private Restaurante[] restaurantes;

    public int getTamanho() {
        return tamanho;
    }

    public Restaurante[] getRestaurantes() {
        return restaurantes;
    }

    public void lerCsv(String caminho) throws Exception {
        BufferedReader leitor = new BufferedReader(new FileReader(caminho));

        restaurantes = new Restaurante[10000];
        tamanho = 0;

        leitor.readLine();

        String linha;
        while ((linha = leitor.readLine()) != null) {
            restaurantes[tamanho++] = Restaurante.parseRestaurante(linha);
        }

        leitor.close();
    }

    public static ColecaoRestaurantes lerCsv() throws Exception {
        ColecaoRestaurantes colecao = new ColecaoRestaurantes();
        colecao.lerCsv("/tmp/restaurantes.csv");
        return colecao;
    }

    public Restaurante buscarPorId(int id) {
        for (int i = 0; i < tamanho; i++) {
            if (restaurantes[i].getId() == id) {
                return restaurantes[i];
            }
        }
        return null;
    }
}