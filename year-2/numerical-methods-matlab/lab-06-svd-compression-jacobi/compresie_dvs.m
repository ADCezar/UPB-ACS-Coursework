function compresie_dvs(nume_fisier, k)

% INPUTS:
%  nume_fisier - sir de caractere reprezentand numele imaginii
%  k - rangul aproximarii

%% SOLUTION START %%
I = imread(nume_fisier);
imshow(I);
disp(size(I));
I = rgb2gray(I);
imshow(I);
disp(size(I));

J = double(I);
[U,S,V] = svd(J);
k = min(k, min(size(S)));

J_k = U(:, 1:k) * S(1:k, 1:k) * V(:, 1:k)';
J_k = uint8(J_k);
imshow(J_k);
%% SOLUTION END %%

end