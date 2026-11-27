% Clasificare Iris folosind CMMP
clear; clc;

% INCARCARE DATE
try
    load('iris.mat', 'iris'); 
catch
    load fisheriris
    species_num = grp2idx(species);
    iris = [meas, species_num]; 
end


% Avem 4 dimensiuni (lungime/latime petala/sepala). Nu putem desena 4D.
% Transpunem X pentru ca in matematica lucram cu vectori coloana (d x N).
X = iris(:, 1:4)'; 
labels = iris(:, 5);
[ell, N] = size(X); % ell = 4 (trasaturi), N = 150 (flori)

% Definim cele 3 probleme binare
classes = [1, 2, 3];
nume_clase = {'Setosa', 'Versicolor', 'Virginica'};

% Matrice pentru a stoca modelele (c si d) pentru fiecare clasa
% Ne va ajuta la partea finala de decizie
W_all = zeros(ell + 1, 3); 

for i = 1:length(classes)
    target_class = classes(i);
    fprintf('\n--- Clasificator: %s vs Restul ---\n', nume_clase{i});
    
    % CONSTRUIRE SISTEM
    % b = +1 daca e floarea cautata, -1 daca e oricare alta
    b = -ones(N, 1);
    b(labels == target_class) = 1;
    
    % A = [X' 1]. Adaugam coloana de 1 pentru termenul liber (bias/intercept).
    % Fara bias, hiperplanul ar trece obligatoriu prin origine (0,0,0,0).
    A = [X', ones(N, 1)];
    
    % REZOLVARE
    % Gasim hiperplanul care separa cel mai bine clasa i de restul
    w = CMMP(A, b);
    
    % Salvam modelul pentru mai tarziu
    W_all(:, i) = w;
    
    % Parametrii separatori
    c = w(1:ell);
    d = w(ell+1);
    
    % EVALUARE
    % Calculam scorul brut: val = c'*x + d
    pred_vals = c' * X + d;
    pred_labels = sign(pred_vals); % +1 sau -1
    
    % Matrice de confuzie (manuala)
    conf_mat = zeros(2,2);
    idx_target = (labels == target_class); % Unde este +1 in realitate
    
    % Diagonala principala = predictii corecte
    conf_mat(1,1) = sum(pred_labels(idx_target) == 1);  % TP: E Setosa, zice Setosa
    conf_mat(2,2) = sum(pred_labels(~idx_target) == -1);% TN: Nu e Setosa, zice Nu
    
    % Diagonala secundara = greseli
    conf_mat(1,2) = sum(pred_labels(idx_target) == -1); % FN: E Setosa, zice Nu (scapare)
    conf_mat(2,1) = sum(pred_labels(~idx_target) == 1); % FP: Nu e Setosa, zice Setosa (alarma falsa)
    
    disp('Matrice de confuzie (Binar):');
    disp(conf_mat);
    
    acuratete = trace(conf_mat) / N * 100;
    fprintf('Acuratete: %.2f%%\n', acuratete);
end


fprintf('\n--- TESTARE FLOARE NOUA (Metoda Max-Score) ---\n');

% Sa zicem ca avem o floare noua (vector coloana 4x1)
v_nou = X(:, 55); % Luam una din setul de date (ex: un Versicolor)
disp(['Clasa reala a florii alese: ' nume_clase{labels(55)}]);

% Calculam scorul pentru fiecare din cele 3 clasificatoare
% Score_i = w_i' * [v; 1]
scoruri = W_all' * [v_nou; 1]; 

disp('Scorurile obtinute pentru fiecare clasa:');
for i=1:3
    fprintf('scor(%s) = %f\n', nume_clase{i}, scoruri(i));
end

% REGULA DE DECIZIE:
% Floarea apartine clasei care a dat scorul maxim (cel mai mare numar).
% Chiar daca toate sunt negative, luam valoarea cea mai apropiata de +1 (cea mai mare).
[max_score, index_decizie] = max(scoruri);

fprintf('Decizie finala: Floarea este %s\n', nume_clase{index_decizie});

if index_decizie == labels(55)
    disp('Clasificare CORECTA');
else
    disp('Clasificare GRESITA');
end