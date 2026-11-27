public class MonitorizareAutobuze {
    public static void main(String[] args) {
        // 52 saptamani intr-un an, 7 zile pe saptamana
        int[][] intarziate = new int[52][7];

        // valori random (intre 0 si 5 intarzieri pe zi) pentru testare
        for (int sapt = 0; sapt < intarziate.length; sapt++) {
            for (int zi = 0; zi < intarziate[sapt].length; zi++) {
                intarziate[sapt][zi] = (int) (Math.random() * 6);
            }
        }

        // calculul zilelor in care autobuzul a intarziat mai mult de doua ori (> 2)
        int zileCuPesteDouaIntarzieri = 0;

        for (int sapt = 0; sapt < intarziate.length; sapt++) {
            for (int zi = 0; zi < intarziate[sapt].length; zi++) {
                if (intarziate[sapt][zi] > 2) {
                    zileCuPesteDouaIntarzieri++;
                }
            }
        }

        System.out.println("Numarul de zile din an in care autobuzul a intarziat mai mult de doua ori: " + zileCuPesteDouaIntarzieri);
    }
}
