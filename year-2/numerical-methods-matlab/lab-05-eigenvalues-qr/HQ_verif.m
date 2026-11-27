n = 3;
A = randn(n);
[Q,H] = HQ(A);
H2 = hess(A);
norm(H-H2)