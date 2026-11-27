function [Q,A] = HQ(A)
%% Algoritmul HQ - reducerea la forma Hessenberg
% INPUTS:
%   A    -- matrice aleatoare de dimensiune (n, n), 
%
% OUTPUT:
%   Q    -- matricea de transformare (n, n) 
%   A    -- matricea in forma Hessenberg (n, n) 

%% SOLUTION START %%
n = length(A);
Q = eye(n);
    
    % ultimul element (n, n-1) ramane sub diagonala (specific Hessenberg).
    for k = 1:n-2
        % calculam reflectorul care curata coloana k (de la k+2 in jos)
        % vrem sa pastram sub-diagonala (k+1), deci lucram pe A(k+1:n, k)
        [u, beta, A(k+1:n, k)] = Z(A(k+1:n, k));

        % aplicam la stanga (pe linii) - afecteaza liniile k+1:n
        A(k+1:n, k+1:n) = As(u, beta, A(k+1:n, k+1:n));

        % aplicam la dreapta (pe coloane) - afecteaza coloanele k+1:n
        A(1:n, k+1:n) = Ad(A(1:n, k+1:n), u, beta);
        
        % acumulam transformarile in Q
        Q(1:n, k+1:n) = Ad(Q(1:n, k+1:n), u, beta);
    end
%% SOLUTION END %%

end