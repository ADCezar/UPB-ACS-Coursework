function [x] = s_inf_tr(L,b)
%%% Rezolvarea unui sistem determinat inferior triunghiular
% INPUTS:
%   A -- matrice aleatoare inferior triunghiular? de dimensiune (n,n)
%   b -- vector aleator de dimensiune (n,1)
%
% OUTPUTS:
%   x -- vectorul solu?ie al sistemului de dimensiune (n,1)

%% SOLUTION START %%
[n, ~] = size(L);  
x = zeros(n,1);    


% parcurgem fiecare ecuatie de la 1 la n
for i = 1:n
    s = b(i); % stocam suma valorilor
    for j = 1:i-1
        s = s - L(i,j) * x(j); % scadem valorile cunoscute
    end
    x(i) = s / L(i,i); % aflam x (prima data x1)
end
%% SOLUTION END %%
end
