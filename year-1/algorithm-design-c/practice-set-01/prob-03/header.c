
int factorial(int n){
    int fact;
    if(n == 0 || n == 1){
        return 1;
    }

    return n * factorial(n-1);
}