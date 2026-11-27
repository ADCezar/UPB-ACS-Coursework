public class PosNeg {
    boolean posNeg(int a, int b, boolean negativ) {
        boolean val = false;
        if (negativ) {
            if ((a * b) < 0) {
                // pos si neg
                val = false;
            } else {
                // ac semn
                if (a < 0) {
                    val = true;
                } else {
                    val = false;
                }
            }
        } else {
            // negative, return false
            val = ((a * b) < 0);
        }
        return val;
    }
}