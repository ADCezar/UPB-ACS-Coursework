function [U] = uinv(U)
%%% Inversarea unei matrici superior triunghiulare
% INPUTS:
%   U -- matrice aleatoare superior triunghiulara de dimensiune (n,n)
% OUTPUTS:
%   U -- matrice superior triunghiulara 

%% SOLUTION START %%
[n, ~] = size(U);
for j = n : -1 : 1          %parcurgem coloanele invers
    U(j, j) = 1 / U(j, j);  %inversam elementul de pe diagonala
    if(j == 1)
        break;
    end

    for i = j-1 : -1 : 1    %calcul elemente de deasupra diagonalei
        U(i,j) = (-1) * (U(i, i+1:j) * U(i+1:j, j)) / U(i,i);  %linia i din U_inv * coloana j din U
    end
end
%% SOLUTION END %%
end