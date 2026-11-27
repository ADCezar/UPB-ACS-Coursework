function [A] = inv_gpp(A)
%%% Inversarea unei matrici utilizand eliminarea gaussiana cu pivotare
%%% partiala
% INPUTS:
%   A -- matrice aleatoare de dimensiune (n,n)
% OUTPUTS:
%   A -- matrice de dimensiune (n,n) 

%% SOLUTION START %%
[n, ~] = size(A);

[A, p] = gpp(A);
A = uinv(A);


for k = n-1:-1:1
    m = zeros(n, 1);
    for i = k+1 : n          %extragem multiplicatorii din partea de jos
        m(i) = A(i, k);
    end
    
    for i = 1:k             %aplicam transformarile pe coloana k
        A(i,k) = A(i,k) - A(i, k+1:n) * m(k+1:n);
    end

    for i = k+1:n
        A(i,k) = (-1) * A(i, k+1:n) * m(k+1:n);
    end

    if p(k) ~= k            %permutarea coloanelor
        A(:, [k, p(k)]) = A(:, [p(k), k]);
    end
end
%% SOLUTION END %%
end