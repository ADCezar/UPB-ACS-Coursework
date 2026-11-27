function [A] = Ad(A,u,beta)
%% Pasul Ad din HQ(inmultire la dreapta cu un reflector)
% INPUTS:
%   A    -- matricea care se inmulteste (n, n),
%   u    -- vectorul definitoriu al reflectorului (n, 1),   
%   beta -- scalarul definitoriu al reflectorului 
%
% OUTPUT:
%   A    -- matricea care se inmulteste (n, n) 

%% SOLUTION START %%
[m, ~] = size(A);
    
    for i = 1:m
        tau = (A(i,:) * u) / beta;
        A(i,:) = A(i,:) - tau * u';
    end
%% SOLUTION END %%

end