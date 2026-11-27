n = 5;
m = 4;
A = randn(n,m);
[f,g,U,V] = JQ(A);
J = diag(f) + diag(g,1);
J = [J; zeros(n-m, m)];
norm(U*J*V' - A)