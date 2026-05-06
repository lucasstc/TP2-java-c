import java.io.*;
import java.util.*;

// ================= DATA =================
class Data {
    int ano, mes, dia;

    Data(int ano, int mes, int dia){
        this.ano = ano;
        this.mes = mes;
        this.dia = dia;
    }

    static Data ler(String s){
        String[] partes = s.split("-");
        return new Data(
            Integer.parseInt(partes[0]),
            Integer.parseInt(partes[1]),
            Integer.parseInt(partes[2])
        );
    }

    int anoValor(){ return ano; }

    String toStringFormatado(){
        return String.format("%02d/%02d/%04d", dia, mes, ano);
    }
}

// ================= HORA =================
class Hora {
    int hora, minuto;

    Hora(int h, int m){
        hora = h;
        minuto = m;
    }

    static Hora ler(String s){
        String[] p = s.split(":");
        return new Hora(
            Integer.parseInt(p[0]),
            Integer.parseInt(p[1])
        );
    }

    String toStringFormatado(){
        return String.format("%02d:%02d", hora, minuto);
    }
}

// ================= RESTAURANTE =================
class Restaurante {
    int id, capacidade, faixaPreco;
    String nome, cidade;
    double avaliacao;
    String[] tipos;
    Hora abertura, fechamento;
    Data data;
    boolean aberto;

    static Restaurante criar(String linha){
        String[] campos = linha.split(",");

        Restaurante r = new Restaurante();

        r.id = Integer.parseInt(campos[0]);
        r.nome = campos[1];
        r.cidade = campos[2];
        r.capacidade = Integer.parseInt(campos[3]);
        r.avaliacao = Double.parseDouble(campos[4]);

        r.tipos = campos[5].split(";");
        r.faixaPreco = campos[6].length();

        String[] h = campos[7].split("-");
        r.abertura = Hora.ler(h[0]);
        r.fechamento = Hora.ler(h[1]);

        r.data = Data.ler(campos[8]);
        r.aberto = Boolean.parseBoolean(campos[9]);

        return r;
    }

    String imprimir(){
        String tiposStr = String.join(",", tipos);
        String precoStr = "$".repeat(faixaPreco);

        return String.format(
        "[%d ## %s ## %s ## %d ## %.1f ## [%s] ## %s ## %s-%s ## %s ## %b]",
        id, nome, cidade, capacidade, avaliacao,
        tiposStr, precoStr,
        abertura.toStringFormatado(),
        fechamento.toStringFormatado(),
        data.toStringFormatado(),
        aberto
        );
    }
}

// ================= COLECAO =================
class Colecao {
    Restaurante[] lista;
    int tamanho;

    void carregar() throws Exception{
        BufferedReader br = new BufferedReader(new FileReader("/tmp/restaurantes.csv"));

        lista = new Restaurante[10000];
        tamanho = 0;

        br.readLine();

        String linha;
        while((linha = br.readLine()) != null){
            lista[tamanho++] = Restaurante.criar(linha);
        }

        br.close();
    }

    Restaurante procurar(int id){
        for(int i = 0; i < tamanho; i++){
            if(lista[i].id == id)
                return lista[i];
        }
        return null;
    }
}

// ================= FILA =================
class Fila {
    Restaurante[] vet;
    int ini, fim;

    Fila(int capacidade){
        vet = new Restaurante[capacidade + 1];
        ini = fim = 0;
    }

    boolean estaCheia(){
        return (fim + 1) % vet.length == ini;
    }

    Restaurante remover(){
        Restaurante r = vet[ini];
        ini = (ini + 1) % vet.length;
        return r;
    }

    void inserir(Restaurante r){
        if(estaCheia()){
            System.out.println("(R)" + remover().nome);
        }
        vet[fim] = r;
        fim = (fim + 1) % vet.length;
    }

    int calcularMedia(){
        int soma = 0, qtd = 0;

        for(int i = ini; i != fim; i = (i + 1) % vet.length){
            soma += vet[i].data.anoValor();
            qtd++;
        }

        return (int)Math.round((double)soma / qtd);
    }

    void exibir(){
        for(int i = ini; i != fim; i = (i + 1) % vet.length){
            System.out.println(vet[i].imprimir());
        }
    }
}

// ================= MAIN =================
public class q13 {

    public static void main(String[] args) throws Exception {

        Scanner sc = new Scanner(System.in);

        Colecao colecao = new Colecao();
        colecao.carregar();

        Fila fila = new Fila(5);

        int id;
        while((id = sc.nextInt()) != -1){
            fila.inserir(colecao.procurar(id));
            System.out.println("(I)" + fila.calcularMedia());
        }

        int n = sc.nextInt();

        for(int i = 0; i < n; i++){
            String comando = sc.next();

            if(comando.equals("I")){
                int x = sc.nextInt();
                fila.inserir(colecao.procurar(x));
                System.out.println("(I)" + fila.calcularMedia());
            } else if(comando.equals("R")){
                System.out.println("(R)" + fila.remover().nome);
            }
        }

        fila.exibir();

        sc.close();
    }
}