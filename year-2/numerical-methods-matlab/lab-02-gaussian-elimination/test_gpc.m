A = rand(4);
[A_out, p, q] = gpc(A);

disp(A);
disp('Matricea transformată A_out:');
disp(A_out);
disp('Vectorul p (perm. de linii):');
disp(p);
disp('Vectorul q (perm. de coloane):');
disp(q);
