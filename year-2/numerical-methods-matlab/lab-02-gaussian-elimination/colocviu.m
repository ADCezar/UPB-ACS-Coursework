n = 6;

U = triu(rand(n));
b = rand(n, 1);
x = s_sup_tr(U, b);

disp(x);
norm(U*x -b)