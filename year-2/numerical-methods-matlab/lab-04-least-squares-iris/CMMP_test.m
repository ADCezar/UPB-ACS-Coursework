m = 10; n = 4;       % Sistem supradeterminat
A = randn(m, n);
b = randn(m, 1);

x_meu = CMMP(A, b);

x_matlab = A \ b;

norm(x_meu - x_matlab)