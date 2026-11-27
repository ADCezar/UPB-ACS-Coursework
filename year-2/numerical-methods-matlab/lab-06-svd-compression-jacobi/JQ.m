function [f,g,U,V] = JQ(A)
% INPUT:
%  A - matrice de dimensiune (m, n), cu m>n
% OUTPUTS:
%  f - vector (n) elemente diagonale J
%  g - vector (n-1) elemente supradiagonale J 
%  U - matrice ortogonala (m, m) 
%  V - matrice ortogonala (n, n)

[m, n] = size(A);

%% SOLUTION START %%
U = eye(m);
V = eye(n);

for k = 1:n % Reflector stanga (pentru coloana k, sub diagonala)
            % Vrem zerouri pe A(k+1:m, k)
    s = 0;
    for i = k:m
        s = s + A(i,k)^2;   % Calculam norma vectorului coloana A(k:m, k)
    end
    sigma = sign(A(k,k)) * sqrt(s); % Calculam sigma (norma cu semn opus primului element pentru stabilitate)
    
    % Construim vectorul u (vectorul Householder)
    u = zeros(m, 1);
    u(k) = A(k,k) + sigma;  % Elementul pivot modificat

    for i = k+1:m
        u(i) = A(i,k); % Restul elementelor raman la fel
    end
    
    beta = u(k) * sigma;

    A(k,k) = -sigma; % setam direct rezultatul pe coloana k (economie de calcule)
                        % restul elementelor sub A(k,k) devin teoretic 0
    
    
    for j = k+1:n   % Aplicam reflectorul la STANGA asupra restului matricei A

        tau = 0;
        for i = k:m
                tau = tau + u(i) * A(i,j);
        end
        tau = tau / beta;
            

        for i = k:m   % Actualizam coloana j
            A(i,j) = A(i,j) - tau * u(i);
        end
    end
        

    for i = 1:m   % Acumulam transformarea in U

        tau = 0;
        for j = k:m
                tau = tau + U(i,j) * u(j);
        end
        tau = tau / beta;
            
        for j = k:m
            U(i,j) = U(i,j) - tau * u(j);
        end
    end

    

    if k < n-1 % reflector dreapta (Pentru a anula la dreapta)
                % Vrem zerouri pe linia k, de la coloana k+2 incolo.
        s = 0;  % Calculam norma vectorului linie A(k, k+1:n)
        for j = k+1:n
            s = s + A(k,j)^2;
        end
        sigma = sign(A(k,k+1)) * sqrt(s);
        

        v = zeros(n, 1);  % Construim vectorul v (Householder pentru dreapta)
        v(k+1) = A(k,k+1) + sigma;
        for j = k+2:n
            v(j) = A(k,j);
        end
        
        gamma_val = v(k+1) * sigma;

        A(k,k+1) = -sigma;
        
            % Aplicam reflectorul la dreapta asupra lui A
        if gamma_val ~= 0
            for i = k+1:m

                tau = 0;
                for j = k+1:n
                    tau = tau + A(i,j) * v(j);
                end
                tau = tau / gamma_val;
                
                for j = k+1:n
                    A(i,j) = A(i,j) - tau * v(j);
                end
            end
            

            for i = 1:n  % Acumulam transformarea in V

                tau = 0;
                for j = k+1:n
                    tau = tau + V(i,j) * v(j);
                end
                tau = tau / gamma_val;
                
                for j = k+1:n
                    V(i,j) = V(i,j) - tau * v(j);
                end
            end
        end
    end
end

% Extragem rezultatele finale din matricea A modificata
f = diag(A);  % Diagonala principala
g = diag(A, 1);  % Supra diagonala

%% SOLUTION END %%
end