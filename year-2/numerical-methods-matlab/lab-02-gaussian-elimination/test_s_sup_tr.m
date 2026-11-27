U = triu(rand(4));
b = rand(4,1);
x = s_sup_tr(U, b);

disp(norm(U*x - b));