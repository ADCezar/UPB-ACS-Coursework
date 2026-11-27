function [x] = s_sup_tr(A,b)
%%% Rezolvarea unui sistem determinat superior triunghiular
% INPUTS:
%   A -- matrice aleatoare superior triunghiular? de dimensiune (n,n)
%   b -- vector aleator de dimensiune (n,1)
%
% OUTPUTS:
%   x -- vectorul solu?ie al sistemului de dimensiune (n,1)

%% SOLUTION START %%
[n, ~] = size(A);
x = zeros(n,1);

% parcurgem fiecare ecuatie de la n la 1
for i = n:-1:1
    s = b(i); % stocam suma valorilor
    for j = i+1:n
        s = s - A(i,j) * x(j); % scadem valorile cunoscute
    end
    
    x(i) = s / A(i,i); % aflam x (prima data xn)
end
%% SOLUTION END %%
end

