n = 3;
A = randn(n); % Generam o matrice simetrica initial (ca sa avem valori proprii reale garantat)
A = A + A';
maxiter = 1000;
tol = 1e-5;

S = QR(A, tol, maxiter);
S2 = schur(A);
[Q, D] = eig(A);

disp(S);
disp(S2);