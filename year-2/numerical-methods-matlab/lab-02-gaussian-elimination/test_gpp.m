A = rand(4);
[A_out, p] = gpp(A);

disp(A);
disp('Matricea transformată A_out (U + µ sub diagonală):');
disp(A_out);
disp('Vectorul p (perm. de linii):');
disp(p);
