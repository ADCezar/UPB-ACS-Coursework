m = 5; n = 3;        % matrice dreptunghiulară (m > n)
A = randn(m, n);

[A_out, ~, ~] = TORT(A);
R_meu = triu(A_out(1:n, :)); % extragem triunghiul superior (R)

% apelăm funcția nativă MATLAB
[~, R_matlab] = qr(A, 0);

% verificăm diferența în modul (din cauza semnelor +/-)
norm(abs(R_meu) - abs(R_matlab))