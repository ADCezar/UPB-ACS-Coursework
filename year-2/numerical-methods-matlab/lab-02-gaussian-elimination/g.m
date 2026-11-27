function [A] = g(A)
%%% Eliminare Gaussian?
% INPUTS:
%   A -- matrice aleatoare de dimensiune (n,n)
% OUTPUTS:
%   A -- matrice superior triunghiular? cu multiplicatorii gaussieni
%        în triunghiul inferior de dimensiune (n,n)

%% SOLUTION START %%
[n, ~] = size(A);

for k = 1:n-1
    if A(k,k) == 0
        error('Pivot nul');
    end

    for i = k+1:n
        A(i,k) = A(i,k) / A(k,k); % calculcam multiplicatorul gaussian (mu) cu care inmultim linia k pentru a anula A(i,k)
        for j = k+1:n             % el ramane stocat in A(i,k) (valoarea reala e 0, dar ne folosim de spatiul liber)
            A(i,j) = A(i,j) - A(i,k) * A(k,j); % actualizam, scadem liniile pentru a crea 0 sub diagonala
        end
    end
end
%% SOLUTION END %%
end

