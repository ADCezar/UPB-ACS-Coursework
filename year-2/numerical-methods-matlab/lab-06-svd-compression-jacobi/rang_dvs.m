
% Descompunerea valorilor singulare si rangul numeric al numei matrici

% A - matrice aleatoare de dimensiune (m, n)
% B - matrice aleatoare de dimensiune (m, r)
% C - matrice aleatoare de dimensiune (r, n)
% D - matrice aleatoare de dimensiune (m, n)
% sigma - scalar


%% SOLUTION START %%

m = 10;
n = 6;
r = 3;

B = randn(m, r);
C = randn(r, n);
D = randn(m, n);

sigma_values = [0, 0.1, 1];

fprintf('Analiza valorilor singulare:\n');

for sigma = sigma_values
    A = B * C + sigma * D;
    s = svd(A);
    
    fprintf('%-10.4f %-10.4f %-10.4f %-10.4f %-10.4f %-10.4f %-10.4f\n', sigma, s(1), s(2), s(3), s(4), s(5), s(6));
end

sigma = 0.1;
A = B * C + sigma * D;
s = svd(A);

% Pt sigma = 0, sunt 3 valori singulare nenule

% Pe masura ce sigma creste, valorile singulare nule cresc
% proportional cu zgomotul, iar cele nenule sunt usor perturbate


%% SOLUTION END %%