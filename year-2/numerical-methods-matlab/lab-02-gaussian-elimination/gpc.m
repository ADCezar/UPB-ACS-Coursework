function [A, p, q] = gpc(A)
%%% Eliminare Gaussian? cu pivotare complet?
% INPUTS:
%   A -- matrice aleatoare de dimensiune (n,n)
% OUTPUTS:
%   A -- matrice superior triunghiular? cu multiplicatorii gaussieni
%        în triunghiul inferior de dimensiune (n,n)
%   p -- vectorul de permut?ri la nivel de linie
%   q -- vectorul de permut?ri la nivel de coloan?

%% SOLUTION START %%
[n, ~] = size(A);
p = 1:n;
q = 1:n;

for k = 1:n-1               %cautam maxim global in submatricea k:n x k:n
    max_val = 0;
    ik = k;
    jk = k;
    for i = k:n
        for j = k:n
            if abs(A(i,j)) > max_val
                max_val = abs(A(i,j));
                ik = i;
                jk = j;
            end
        end
    end

    if max_val == 0
        error('Matrice singularã la pasul %d!', k);
    end

    p(k) = ik;
    q(k) = jk;

    for j = k:n         % permutare linia k si ik
        temp = A(k,j);
        A(k,j) = A(ik,j);
        A(ik,j) = temp;
    end

    for i = 1:n         % permutare coloana k si jk
        temp = A(i,k);
        A(i,k) = A(i,jk);
        A(i,jk) = temp;
    end

    for i = k+1:n               % eliminare  gaussiana
        A(i,k) = A(i,k) / A(k,k);

        for j = k+1:n
            A(i,j) = A(i,j) - A(i,k) * A(k,j);
        end
    end

end
%% SOLUTION END %%
end