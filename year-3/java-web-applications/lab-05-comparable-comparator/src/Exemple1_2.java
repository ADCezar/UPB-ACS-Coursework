import java.util.Arrays;

public class Exemple1_2 {
    public static void main(String[] args) {
        

        System.out.println("Utilizare copyOf()");
        int[] numere = { 1, 2, 3 };
        int[] newArray = Arrays.copyOf(numere, 4);
        
        System.out.println("Array original: " + Arrays.toString(numere));
        System.out.println("Array copiat (dimensiune 4): " + Arrays.toString(newArray));

        
        System.out.println("\nUtilizare binarySearch()");
        int[] prime = { 2, 3, 5, 7, 11, 13, 17, 19 };
        int indexGasit = Arrays.binarySearch(prime, 13);
        int indexNegasit = Arrays.binarySearch(prime, 4);
        
        System.out.println("Indexul pentru elementul 13 este: " + indexGasit);
        System.out.println("Indexul pentru elementul 4 este: " + indexNegasit);

        

        // array String[] args
        System.out.println("\nArgumentele primite din linia de comanda");
        
        if (args.length == 0) {
            System.out.println("Nu a fost transmis niciun argument din terminal.");
        } else {
            for (String arg : args) {
                System.out.println(arg);
            }
        }
    }
}