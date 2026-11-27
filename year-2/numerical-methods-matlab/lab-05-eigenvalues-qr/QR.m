function [H] = QR(A,tol,maxiter)
%% Algoritmul QR - calculul formei Schur reale
% INPUTS:
%   A       -- matrice aleatoare de dimensiune (n, n),   
%   tol     -- nivel de tolerant? (0 < tol < 1),
%   maxiter -- numar maxim de iteratii
%
% OUTPUT:
%   H    -- matricea in forma schur reala (n, n)
%
% OBSERVATII:
%   1. Adaugati si conditia de oprire cand se atinge
%      numarul maxim de iteratii(maxiter) similar cu MP
%   2. Cand laboratorul este gata de incarcat pe moodle,
%      asigurati-va ca toate instructiunile disp()
%      sunt comentate.

%% SOLUTION START %%
[Q, H] = HQ(A);
    
    iter = 0;
    n = length(H);
    m = n; % Dimensiunea activa a matricei (m x m)
    
    while m > 1

        if iter >= maxiter
            disp('S-a atins numarul maxim de iteratii in QR.');
            break;
        end

        mu = H(m,m); % Alegem shift-ul (estimare valoare proprie)

        for i = 1:m
            H(i,i) = H(i,i) - mu;   % Scadem shift-ul (H - mu*I)                  
        end                         % Facem asta doar pe blocul activ m x m       
        

        [Q_tilda, R] = qr(H(1:m, 1:m)); % Factorizare QR a blocului decalat
        
        H(1:m, 1:m) = R * Q_tilda;  % Reconstructie inversa: R * Q + mu*I
        
        for i = 1:m
            H(i,i) = H(i,i) + mu;  % Adaugam shift-ul la loc
        end
        

        % Trebuie sa actualizam si restul matricei (dreapta sus) ca sa ramana consistenta
        if m < n
            H(1:m, m+1:n) = Q_tilda' * H(1:m, m+1:n);
        end

        Q(:, 1:m) = Q(:, 1:m) * Q_tilda;
        
        iter = iter + 1;
        

        % Conditia de DEFLATIE
        % Daca elementul sub-diagonal H(m, m-1) e aproape zero,
        % inseamna ca H(m,m) s-a decuplat si este o valoare proprie finala.
        if abs(H(m, m-1)) < tol
            H(m, m-1) = 0;
            m = m - 1;
        end
    end
%% SOLUTION END %%

end