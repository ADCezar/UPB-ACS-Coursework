import java.util.*;

public class Exemple3_7 {
    public static void main(String[] args) {
        // Exemplul 3: List si ArrayList (adaugare, setare, duplicate, cautare, sortare)
        List<String> myList = new ArrayList<>();
        myList.add("Hello");
        myList.add("World");
        myList.add("Hello"); // Element duplicat permis in List
        myList.add("Java");
        myList.set(1, "Bucuresti"); // Modificarea unui element existent
        
        System.out.println("Prima aparitie 'Hello': " + myList.indexOf("Hello"));
        System.out.println("Ultima aparitie 'Hello': " + myList.lastIndexOf("Hello"));
        
        Collections.sort(myList); // Sortare alfabetica
        
        // Exemplul 4: Iterarea cu iterator
        System.out.println("\nIterare lista cu Iterator:");
        Iterator<String> it = myList.iterator();
        while (it.hasNext()) {
            System.out.println(it.next());
        }

        // Exemplul 5: Set si HashSet
        System.out.println("\nVerificare Set (duplicate):");
        Set<String> mySet = new HashSet<>();
        mySet.add("Hello");
        if (mySet.add("Hello")) {
            System.out.println("Adaugare succes (nu va ajunge aici)");
        } else {
            System.out.println("Adaugare esuata: elementul exista deja in Set!");
        }

        // Exemplul 6: Conversii (Queue -> List -> Set)
        System.out.println("\nConversii intre colectii:");
        Queue<String> queue = new LinkedList<>();
        queue.add("Unu");
        queue.add("Doi");
        queue.add("Trei");
        
        List<String> convertedList = new ArrayList<>(queue); // Queue in List
        convertedList.add("Doi"); // duplicat intentionat
        
        Set<String> convertedSet = new HashSet<>(convertedList); // List in Set
        System.out.println("Elemente in List (cu duplicate): " + convertedList.size());
        System.out.println("Elemente in Set (fara duplicate): " + convertedSet.size());

        // Map si HashMap
        System.out.println("\nUtilizare Map si HashMap:");
        Map<String, String> map = new HashMap<>();
        map.put("1", "Luni");
        map.put("2", "Marti");
        System.out.println("Dimensiunea map-ului (size): " + map.size());
        System.out.println("Elementul cu cheia '1' (get): " + map.get("1"));
        System.out.println("Toate cheile map-ului (keySet): " + map.keySet());
    }
}