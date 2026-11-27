import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.assertEquals;

class PosNegTest {
    PosNeg pn = null;

    @BeforeEach
    void setUp() {
        pn = new PosNeg();
    }

    // a poz, b neg, negativ=false -> true
    @Test
    void posNegOneNegativeOneFalse() {
        assertEquals(true, pn.posNeg(1, -1, false));
    }

    // a neg, b poz, negativ=false -> true
    @Test
    void posNegNegativeOneOneFalse() {
        assertEquals(true, pn.posNeg(-1, 1, false));
    }

    // ambele negative negativ=true -> true
    @Test
    void posNegNegativeFourNegativeFiveTrue() {
        assertEquals(true, pn.posNeg(-4, -5, true));
    }
}