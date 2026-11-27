public class test {
    public static void main(String[] args) {
        int[] list = { 1, 2, 3, 4, 5 };
        reverse(list);
        for (int i = 0; i < list.length; i++)
            System.out.print(list[i] + " ");
    }

    public static void reverse(int[] list) {
        int[] newList = new int[list.length];
        for (int i = 0; i < list.length; i++) {
            newList[i] = list[list.length - 1 - i];
        }
        list = newList;
    }
}

// programul afiseaza "1 2 3 4 5" deoarece metoda reverse creaza un nou array newList si il atribuie variabilei list dar aceasta 
// atribuire nu afecteaza array-ul original. Pentru a modifica array-ul original, ar trebui trimis ca referinta sau returnat noul array
// si atribuit inapoi la variabila list in metoda main.