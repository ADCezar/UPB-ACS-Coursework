clc; clear; close all;
a = -0.5;
u0 = 1;
iu = 1;
mdl = 'lab6_1';
[xst, ust, yst, ~] = trim(mdl, [], u0, [], [], iu, []);
[A, B, C, D] = linmod(mdl, xst, ust);
sys = ss(A, B, C, D);

%% caracteristica statica

k=1;
for i = 1:10
    u0 = randn(1, 1);
    iu = 1;
    [xst, ust, yst, ~] = trim(mdl, [], u0, [], [], iu, []);
    yst_vec(i) = yst;
    ust_vec(i) = ust;
end

[us, idx] = sort(ust_vec);
ys = yst_vec(idx);
figure;
plot(us, ys, 'o-');