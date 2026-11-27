import java.util.Arrays;
import java.util.Comparator;

class Person {
    private String firstName;
    private String lastName;

    public Person(String lastName, String firstName) {
        this.firstName = firstName;
        this.lastName = lastName;
    }

    public String getFirstName() { return firstName; }
    public String getLastName() { return lastName; }

    @Override
    public String toString() {
        return lastName + " " + firstName;
    }
}

// ex 8: sortare prin clasa comparator
class FirstNameComparator implements Comparator<Person> {
    @Override
    public int compare(Person p1, Person p2) {
        return p1.getFirstName().compareToIgnoreCase(p2.getFirstName());
    }
}

public class ExempluComparator {
    public static void main(String[] args) {
        Person[] persoane = {
            new Person("Ion", "Andrei"),
            new Person("Stanciu", "Mihnea"),
            new Person("Radu", "Ionut")
        };

        // sortare
        Arrays.sort(persoane, new FirstNameComparator());

        System.out.println("Persoane sortate folosind FirstNameComparator:");
        for (Person p : persoane) {
            System.out.println(p);
        }
    }
}