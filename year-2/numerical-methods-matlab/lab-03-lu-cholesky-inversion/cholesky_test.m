n = 3;
A = randn(n);
A = A * A';

C = cholesky(A);
L = tril(C);

norm(A - L*L')