import java.util.Arrays;

// comparable pentru ordine de comparare
class Elephant implements Comparable<Elephant> {
    public float weight;
    public int age;

    public Elephant(float weight, int age) {
        this.weight = weight;
        this.age = age;
    }

    // Ex 7: utilizarea compareTo
    @Override
    public int compareTo(Elephant altElefant) {
        if (this.weight > altElefant.weight) {
            return 1;
        } else if (this.weight < altElefant.weight) {
            return -1;
        } else {
            // daca greutatea e egala, sortam dupa varsta
            return Integer.compare(this.age, altElefant.age);
        }
    }

    @Override
    public String toString() {
        return "Elefant [Greutate: " + weight + ", Varsta: " + age + "]";
    }
}

public class ExempluComparable {
    public static void main(String[] args) {
        Elephant[] elefanti = {
            new Elephant(120.5f, 20),
            new Elephant(100.0f, 25),
            new Elephant(100.0f, 20)
        };

        Arrays.sort(elefanti); // se apeleaza compareTo
        
        System.out.println("Elefanti sortati (Natural Order):");
        for (Elephant e : elefanti) {
            System.out.println(e);
        }
    }
}