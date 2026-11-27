function [A, p] = gpp(A)
%%% Eliminare Gaussian? cu pivotare par?ial?
% INPUTS:
%   A -- matrice aleatoare de dimensiune (n,n)
% OUTPUTS:
%   A -- matrice superior triunghiular? cu multiplicatorii gaussieni
%        în triunghiul inferior de dimensiune (n,n)
%   p -- vectorul de permut?ri la nivel de linie

%% SOLUTION START %%
[n, ~] = size(A);
p = 1:n; % vectorul de permutari

for k = 1:n-1  % cautam maximul pe coloana k, sub diagonala
    max_val = 0;
    ik = k;    % indicele liniei cu elem. maxim
    for i = k:n
        if abs(A(i,k)) > max_val
            max_val = abs(A(i,k)); % salvam maximul gasit
            ik = i;
        end
    end

    if max_val == 0
        error('Matrice singularã la pasul %d!', k);
    end

    p(k) = ik; % tinem minte permutarea

    for j = k:n % schimbam linia k cu ik, cea cu valoarea maxima
        temp = A(k,j);
        A(k,j) = A(ik,j);
        A(ik,j) = temp;
    end

    for i = k+1:n % eliminarea gaussiana
        A(i,k) = A(i,k) / A(k,k);

        for j = k+1:n
            A(i,j) = A(i,j) - A(i,k) * A(k,j);
        end
    end

end
%% SOLUTION END %%
end

