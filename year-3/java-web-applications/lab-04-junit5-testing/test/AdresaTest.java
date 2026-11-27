import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

class AdresaTest {

    @Test
    void testConstructorGetNumeStrada() {
        Adresa a1 = new Adresa("Iuliu Maniu", 4);
        assertEquals("Iuliu Maniu", a1.getNumeStrada());
    }

    @Test
    void testConstructorGetNumarBloc() {
        Adresa a1 = new Adresa("Iuliu Maniu", 4);
        assertEquals(4, a1.getNumarBloc());
    }

    @Test
    void testConstructorEqualsTrue() {
        Adresa a1 = new Adresa("Iuliu Maniu", 4);
        Adresa a2 = new Adresa("Iuliu Maniu", 4);
        assertEquals(a1, a2);
    }

    @Test
    void testConstructorNotEqualsStrada() {
        Adresa a1 = new Adresa("Iuliu Maniu", 4);
        Adresa a2 = new Adresa("Independentei", 4);
        assertNotEquals(a1, a2);
    }

    @Test
    void testConstructorNotEqualsNumar() {
        Adresa a1 = new Adresa("Iuliu Maniu", 4);
        Adresa a2 = new Adresa("Iuliu Maniu", 10);
        assertNotEquals(a1, a2);
    }

    @Test
    void testGetSetNumeStrada() {
        Adresa a1 = new Adresa("Iuliu Maniu", 4);
        a1.setNumeStrada("Unirii"); // modificam strada
        assertEquals("Unirii", a1.getNumeStrada()); // verificam daca s-a modificat
    }
}