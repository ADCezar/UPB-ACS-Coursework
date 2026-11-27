function [y] = MP(A,tol,maxiter,y)
%% Metoda puterii
% INPUTS:
%   A       -- matrice aleatoare de dimensiune (n, n),   
%   tol     -- nivel de tolerant? (0 < tol < 1),
%   maxiter -- numar maxim de iteratii
%   y       -- vector pentru aproximatia initiala(n,1)
%
% OUTPUT:
%   y -- vector propriu normalizat asociat valorii proprii
%        dominante a matricei date(n, 1)


%% SOLUTION START %%
y = y / norm(y); % normalizam vectorul de start
e = 1;
i = 0;
    
    while e > tol
        if i > maxiter
            disp('S-a atins numarul maxim de iteratii fara a se fi obtinut nivelul prescris al tolerantei.');
            break;
        end
        
        z = A * y;
        z = z / norm(z);
        
        %conditia de oprire: coliniaritatea
        e = abs(1 - abs(z' * y));
                    %cosinusul unghiului dintre vectori, daca e 1, vectorii
                    %sunt pataleli
        y = z;
        i = i + 1;
    end
%% SOLUTION END %%

end