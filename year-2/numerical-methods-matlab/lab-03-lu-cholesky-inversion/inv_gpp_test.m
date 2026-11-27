n = 3;
A = randn(n);
inv_A = inv_gpp(A);
norm(A*inv_A - eye(n))