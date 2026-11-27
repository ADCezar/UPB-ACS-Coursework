n = 3;
A = randn(n);
U = triu(A);
inv_U = uinv(U);
norm(U * inv_U - eye(n))