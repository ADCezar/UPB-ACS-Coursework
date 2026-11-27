n = 3;
A = rand(n);
C = crout(A);

L = tril(C);
U = triu(C, 1) + eye(n);

norm(A - L*U)