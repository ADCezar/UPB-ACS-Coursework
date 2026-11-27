n = 3;
maxiter = 100;
tol = 1e-5;
y = randn(n, 1);
A = randn(n);
x = MPI(A, tol, maxiter, y);
lambda = (x' * A * x) / (x' * x);
[Q, D] =  eig(A);
norm(A * x - lambda * x)