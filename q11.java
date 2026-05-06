import java.io.*;
import java.util.*;

// ================= DATA =================
class Dt {
    int a, m, d;

    Dt(int a,int m,int d){this.a=a;this.m=m;this.d=d;}

    static Dt ler(String s){
        String[] p=s.split("-");
        return new Dt(Integer.parseInt(p[0]),
                      Integer.parseInt(p[1]),
                      Integer.parseInt(p[2]));
    }

    String toStr(){
        return String.format("%02d/%02d/%04d",d,m,a);
    }
}

// ================= HORA =================
class Hr {
    int h,min;

    Hr(int h,int min){this.h=h;this.min=min;}

    static Hr ler(String s){
        String[] p=s.split(":");
        return new Hr(Integer.parseInt(p[0]),
                      Integer.parseInt(p[1]));
    }

    String toStr(){
        return String.format("%02d:%02d",h,min);
    }
}

// ================= REST =================
class Rest {
    int id,cap,preco;
    String nome,cidade;
    double nota;
    String[] tipos;
    Hr ini,fim;
    Dt data;
    boolean ativo;

    static Rest ler(String s){
        String[] p=s.split(",");

        Rest r=new Rest();

        r.id=Integer.parseInt(p[0]);
        r.nome=p[1];
        r.cidade=p[2];
        r.cap=Integer.parseInt(p[3]);
        r.nota=Double.parseDouble(p[4]);

        r.tipos=p[5].split(";");
        r.preco=p[6].length();

        String[] h=p[7].split("-");
        r.ini=Hr.ler(h[0]);
        r.fim=Hr.ler(h[1]);

        r.data=Dt.ler(p[8]);
        r.ativo=Boolean.parseBoolean(p[9]);

        return r;
    }

    String exibir(){
        String t=String.join(",",tipos);
        String p="$".repeat(preco);

        return String.format(
        "[%d ## %s ## %s ## %d ## %.1f ## [%s] ## %s ## %s-%s ## %s ## %b]",
        id,nome,cidade,cap,nota,
        t,p,
        ini.toStr(),fim.toStr(),
        data.toStr(),ativo);
    }
}

// ================= BASE =================
class Base {
    Rest[] vet;
    int n;

    void carregar() throws Exception{
        BufferedReader br=new BufferedReader(new FileReader("/tmp/restaurantes.csv"));

        vet=new Rest[10000];
        n=0;

        br.readLine();

        String l;
        while((l=br.readLine())!=null){
            vet[n++]=Rest.ler(l);
        }

        br.close();
    }

    Rest procurar(int id){
        for(int i=0;i<n;i++)
            if(vet[i].id==id)
                return vet[i];
        return null;
    }
}

// ================= LISTA =================
class ListaSeq {
    Rest[] v;
    int n;

    ListaSeq(int tam){
        v=new Rest[tam];
        n=0;
    }

    void insIni(Rest r){
        for(int i=n;i>0;i--) v[i]=v[i-1];
        v[0]=r;
        n++;
    }

    void insFim(Rest r){
        v[n++]=r;
    }

    void insPos(Rest r,int pos){
        for(int i=n;i>pos;i--) v[i]=v[i-1];
        v[pos]=r;
        n++;
    }

    Rest remIni(){
        Rest r=v[0];
        for(int i=0;i<n-1;i++) v[i]=v[i+1];
        n--;
        return r;
    }

    Rest remFim(){
        return v[--n];
    }

    Rest remPos(int pos){
        Rest r=v[pos];
        for(int i=pos;i<n-1;i++) v[i]=v[i+1];
        n--;
        return r;
    }

    void mostrar(){
        for(int i=0;i<n;i++)
            System.out.println(v[i].exibir());
    }
}

// ================= MAIN =================
public class q11 {

    public static void main(String[] args) throws Exception {

        Scanner sc=new Scanner(System.in);

        Base base=new Base();
        base.carregar();

        ListaSeq lista=new ListaSeq(10000);

        int id;
        while((id=sc.nextInt())!=-1){
            lista.insFim(base.procurar(id));
        }

        int m=sc.nextInt();

        for(int i=0;i<m;i++){
            String cmd=sc.next();

            if(cmd.equals("II")){
                lista.insIni(base.procurar(sc.nextInt()));
            }
            else if(cmd.equals("IF")){
                lista.insFim(base.procurar(sc.nextInt()));
            }
            else if(cmd.equals("I*")){
                int pos=sc.nextInt();
                lista.insPos(base.procurar(sc.nextInt()),pos);
            }
            else if(cmd.equals("RI")){
                System.out.println("(R)" + lista.remIni().nome);
            }
            else if(cmd.equals("RF")){
                System.out.println("(R)" + lista.remFim().nome);
            }
            else if(cmd.equals("R*")){
                int pos=sc.nextInt();
                System.out.println("(R)" + lista.remPos(pos).nome);
            }
        }

        lista.mostrar();

        sc.close();
    }
}