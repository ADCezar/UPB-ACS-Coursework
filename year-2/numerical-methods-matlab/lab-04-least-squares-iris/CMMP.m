function [x] = CMMP(A,b)
%% Problema celor mai mici patrate
% INPUTS:
%   A -- matrice aleatoare de dimensiune (m, n), m>n
%        cu coloane liniar independente    
%   b -- vector aleator de dimensiune (m, 1)
%
% OUTPUT:
%   x -- solutia sistemului liniar supradeterminat A*x=b
%        vector de dimensiune (n, 1)


%% SOLUTION START %%
[m, n] = size(A);

% Apelam TORT corectat
[R, U, beta] = TORT(A);

p = min(m-1, n); 
for k = 1:p

    % transpunem U(k:m, k) ca sa avem (1 x n) * (n x 1)
    tau = (U(k:m, k)' * b(k:m)) / beta(k);
    
    b(k:m) = b(k:m) - tau * U(k:m, k); % actualizare vector b
end

% rezolvare sistem superior triunghiular
x = s_sup_tr(R(1:n, :), b(1:n));
%% SOLUTION END %%

end