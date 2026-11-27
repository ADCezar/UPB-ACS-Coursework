import java.util.Scanner;

public class TemperaturiMaximeLunare {

    // a. introducerea temperaturilor pentru fiecare zi
    public static void introducereTemperaturi(double[][] temp, Scanner scanner) {
        for (int sapt = 0; sapt < temp.length; sapt++) {
            System.out.println("--- Saptamana " + (sapt + 1) + " ---");
            for (int zi = 0; zi < temp[sapt].length; zi++) {
                System.out.print("Ziua " + (zi + 1) + ": ");
                while (!scanner.hasNextDouble()) {
                    System.out.print("Valoare invalida! Reintroduceti temperatura: ");
                    scanner.next();
                }
                temp[sapt][zi] = scanner.nextDouble();
            }
        }
        System.out.println("Temperaturile au fost salvate cu succes!\n");
    }

    // b. afisarea tuturor temperaturilor
    public static void afiseazaToateTemperaturile(double[][] temp) {
        System.out.println("\n--- Temperaturile pentru toata luna ---");
        for (int sapt = 0; sapt < temp.length; sapt++) {
            System.out.print("Saptamana " + (sapt + 1) + ": ");
            for (int zi = 0; zi < temp[sapt].length; zi++) {
                System.out.print(temp[sapt][zi] + "°C  ");
            }
            System.out.println();
        }
    }

    // c. afisarea temperaturilor zilnice pentru o sapt
    public static void afiseazaTemperaturiSaptamana(double[][] temp, int saptamana) {
        if (saptamana < 1 || saptamana > 4) {
            System.out.println("Eroare: Saptamana trebuie sa fie intre 1 si 4!");
            return;
        }
        System.out.print("Temperaturile din saptamana " + saptamana + ": ");
        for (int zi = 0; zi < temp[saptamana - 1].length; zi++) {
            System.out.print("Ziua " + (zi + 1) + ": " + temp[saptamana - 1][zi] + "°C | ");
        }
        System.out.println();
    }

    // d.afisarea unei temperaturi dintr-o zi a unei saptamani
    public static void afiseazaTemperaturaZi(double[][] temp, int saptamana, int zi) {
        if (saptamana < 1 || saptamana > 4 || zi < 1 || zi > 7) {
            System.out.println("Eroare: Saptamana (1-4) sau ziua (1-7) este invalida!");
            return;
        }
        System.out.println("Temperatura in saptamana " + saptamana + ", ziua " + zi + " a fost: " 
                           + temp[saptamana - 1][zi - 1] + "°C");
    }

    // e. cea mai calduroasa zi dintr-o saptamana
    public static void afiseazaCeaMaiCalduroasaZi(double[][] temp, int saptamana) {
        if (saptamana < 1 || saptamana > 4) {
            System.out.println("Eroare: Saptamana trebuie sa fie intre 1 si 4!");
            return;
        }
        double maxTemp = temp[saptamana - 1][0];
        int ziMax = 1;

        for (int zi = 1; zi < temp[saptamana - 1].length; zi++) {
            if (temp[saptamana - 1][zi] > maxTemp) {
                maxTemp = temp[saptamana - 1][zi];
                ziMax = zi + 1;
            }
        }
        System.out.println("Cea mai calduroasa zi din saptamana " + saptamana + " a fost ziua " 
                           + ziMax + " cu " + maxTemp + "°C.");
    }

    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);
        // 4 saptamani, 7 zile pe saptamana
        double[][] temperaturi = new double[4][7];
        int optiune;

        do {
            System.out.println("\n================ MENIU ================");
            System.out.println("[1] Introduceti temperaturi");
            System.out.println("[2] Afiseaza toate temperaturile");
            System.out.println("[3] Afiseaza temperaturile unei saptamani");
            System.out.println("[4] Afiseaza temperatura unei zile din saptamana");
            System.out.println("[5] Afiseaza cea mai calduroasa zi dintr-o saptamana");
            System.out.println("[6] Exit");
            System.out.print("Alegeti o optiune: ");

            while (!scanner.hasNextInt()) {
                System.out.print("Optiune invalida! Introduceti un numar intre 1 si 6: ");
                scanner.next();
            }
            optiune = scanner.nextInt();

            switch (optiune) {
                case 1:
                    introducereTemperaturi(temperaturi, scanner);
                    break;
                case 2:
                    afiseazaToateTemperaturile(temperaturi);
                    break;
                case 3:
                    System.out.print("Introduceti numarul saptamanii (1-4): ");
                    int sapt3 = scanner.nextInt();
                    afiseazaTemperaturiSaptamana(temperaturi, sapt3);
                    break;
                case 4:
                    System.out.print("Introduceti numarul saptamanii (1-4): ");
                    int sapt4 = scanner.nextInt();
                    System.out.print("Introduceti numarul zilei (1-7): ");
                    int zi4 = scanner.nextInt();
                    afiseazaTemperaturaZi(temperaturi, sapt4, zi4);
                    break;
                case 5:
                    System.out.print("Introduceti numarul saptamanii (1-4): ");
                    int sapt5 = scanner.nextInt();
                    afiseazaCeaMaiCalduroasaZi(temperaturi, sapt5);
                    break;
                case 6:
                    System.out.println("Iesire din program...");
                    break;
                default:
                    System.out.println("Optiune inexistenta! Alegeti intre 1 si 6.");
            }
        } while (optiune != 6);

        scanner.close();
    }
}