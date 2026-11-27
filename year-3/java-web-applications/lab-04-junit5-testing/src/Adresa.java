public class Adresa {
    private String numeStrada;
    private int numarBloc;

    public Adresa(String strada, int numar) {
        this.numeStrada = strada;
        this.numarBloc = numar;
    }

    public String getNumeStrada() {
        return numeStrada;
    }

    public void setNumeStrada(String numeStrada) {
        this.numeStrada = numeStrada;
    }

    public int getNumarBloc() {
        return numarBloc;
    }

    public void setNumarBloc(int numarBloc) {
        this.numarBloc = numarBloc;
    }

    @Override
    public String toString() {
        return "Strada " + numeStrada + ", Bloc " + numarBloc;
    }

    // compararea continutului a doua obiecte de tip Adresa
    @Override
    public boolean equals(Object o) {
        if (this == o) {
            return true;
        }
        if (o instanceof Adresa) {
            Adresa altaAdresa = (Adresa) o;
            return this.numarBloc == altaAdresa.numarBloc &&
                   this.numeStrada.equals(altaAdresa.numeStrada);
        }
        return false;
    }
}