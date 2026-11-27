function [A] = As(u,beta,A)
%% Pasul As din HQ(inmultire la stanga cu un reflector)
% INPUTS:
%   u    -- vectorul definitoriu al reflectorului (n, 1),   
%   beta -- scalarul definitoriu al reflectorului, 
%   A    -- matricea care se inmulteste (n, n)  
%
% OUTPUT:
%   A    -- matricea care se inmulteste (n, n) 

%% SOLUTION START %%
[~, p] = size(A);

    for j = 1:p
        tau = (u' * A(:,j)) / beta;
        A(:,j) = A(:,j) - tau * u;
    end
%% SOLUTION END %%

end