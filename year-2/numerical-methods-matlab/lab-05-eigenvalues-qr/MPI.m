function [y] = MPI(A,tol,maxiter,y)
%% Metoda puterii inverse
% INPUTS:
%   A       -- matrice aleatoare de dimensiune (n, n),   
%   tol     -- nivel de tolerant? (0 < tol < 1),
%   maxiter -- numar maxim de iteratii
%   y       -- vector pentru aproximatia initiala(n,1)
%
% OUTPUT:
%   y -- vector propriu normalizat al matricei date (n, 1)


%% SOLUTION START %%
n = length(A);
y = y / norm(y);
e = 1;
i = 0;
    
    while e > tol
        if i > maxiter
            disp('S-a atins numarul maxim de iteratii fara a se fi obtinut nivelul prescris al tolerantei.');
            break;
        end
        
        mu = y' * A * y;
        
        z = (mu * eye(n) - A) \ y;
        
        z = z / norm(z);
        
        e = abs(1 - abs(z' * y));
        
        y = z;
        i = i + 1;
    end
%% SOLUTION END %%

end