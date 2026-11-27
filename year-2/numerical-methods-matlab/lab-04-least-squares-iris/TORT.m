function [A, U, beta] = TORT(A)
%% Triangularizare ortogonala cu reflectori
% INPUTS:
%   A -- matrice aleatoare de dimensiune (m, n)
%
% OUTPUT:
%   A -- matrice de dimensiune (m, n) peste care
%        se suprascrie matricea superior triunhiulara R
%   U -- matrice de dimensiune (m, p), unde p = min (m − 1, n)
%   beta -- vector de dimensiune (p, 1), unde p = min (m − 1, n)

%% SOLUTION START %%
[m, n] = size(A);
p = min(m-1, n); %numarul de pasi
U = zeros(m, p); 
beta = zeros(p, 1);

for k = 1:p
    sigma = sign(A(k,k)) * norm(A(k:m, k)); % norma coloanei k, de la diagonala in jos
    
    if sigma == 0
        beta(k) = 0; %coloana e deja 0
    else
        % construim vectorul u (directia normalei la oglinda)
        U(k, k) = A(k,k) + sigma;
        U(k+1:m, k) = A(k+1:m, k);
        
        beta(k) = sigma * U(k,k); %constanta de normalizare
        
        % aplicare pe coloana k
        A(k,k) = -sigma;
        A(k+1:m, k) = 0;
        
        % aplicare pe restul coloanelor
        for j = k+1:n

           tau = (U(k:m, k)' * A(k:m, j)) / beta(k);
           A(k:m, j) = A(k:m, j) - tau * U(k:m, k);
           
        end
    end
end
%% SOLUTION END %%

end