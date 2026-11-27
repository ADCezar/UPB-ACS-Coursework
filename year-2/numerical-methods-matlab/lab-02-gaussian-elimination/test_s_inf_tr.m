L = tril(rand(4));
b = rand(4,1);
x = s_inf_tr(L, b);

norm(L*x - b)