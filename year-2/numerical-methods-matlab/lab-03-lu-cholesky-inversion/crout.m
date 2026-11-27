function [A] = crout(A)
%%% Factorizarea Crout

% INPUTS:
%   A -- matrice aleatoare de dimensiune (n,n)
% OUTPUTS:
%   A -- matrice in care triunghiul inferior e suprascris cu partea utila 
%   a matricii inferior triunghiulare L, iar triunghiul superior cu cea a
%   matricii superior triunghiulare U, astfel incat A = L*U


%% SOLUTION START %%
[n, ~] = size(A);

for i = 1:n             % prima coloana a lui L ramane la fel
    A(i,1) = A(i,1);
end

for j = 2:n
    A(1,j) = A(1,j) / A(1,1); % prima linie A lui U impartita la pivot
end

for k = 2:n
    for i = k:n
        A(i,k) = A(i,k) - A(i, 1:k-1) * A(1:k-1,k); % calcul coloana k a lui L
    end

    if k == n
        break;
    end

    for j = k+1:n
        A(k,j) = (A(k,j) - A(k, 1:k-1)*A(1:k-1, j)) / A(k,k); % calcul linia k a lui U, A(k,k) diferit de 0
    end
end

%% SOLUTION END %%
end