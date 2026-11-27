clc; clear; close all;

m = 1;
l = 1;
b = 0.5;
g = 9.81;

mdl = 'lab6_3';

u0 = 0;
iu = 1;
[xst, ust, yst, ~] = trim(mdl, [], u0, [], [], iu, []);

[A, B, C, D] = linmod(mdl, xst, ust);
sys_lin = ss(A, B, C, D);

vp = eig(A);
disp('Valorile proprii ale matricei A:');
disp(vp);

if all(real(vp) < 0)
    disp('Sistemul liniarizat este asimptotic stabil.');
elseif all(real(vp) <= 0)
    disp('Sistemul liniarizat este la limita de stabilitate (simplu stabil).');
else
    disp('Sistemul liniarizat este instabil.');
end

T = 20;
timp = linspace(0, T, 1000)';
u_sim = 0.5 * double(timp >= 1);

ylin = lsim(sys_lin, u_sim - ust, timp, [0; 0] - xst) + yst;

figure;
plot(timp, ylin, 'b', 'LineWidth', 1.5);
grid on;
xlabel('Timp [s]');
ylabel('Unghi \theta [rad]');
title('Raspunsul sistemului liniarizat');

u_vals = linspace(-8, 8, 25); 
ust_vec = zeros(size(u_vals));
yst_vec = zeros(size(u_vals));

for i = 1:length(u_vals)
    u_curent = u_vals(i);
    iu = 1;
    [xst_i, ust_i, yst_i, ~] = trim(mdl, [0; 0], u_curent, [], [], iu, []);
    ust_vec(i) = ust_i;
    yst_vec(i) = yst_i;
end

[us, idx] = sort(ust_vec);
ys_neliniar = yst_vec(idx);

K_static = dcgain(sys_lin);
ys_liniar = yst + K_static * (us - ust);

figure;
plot(us, ys_neliniar, 'bo-', 'LineWidth', 1.5); hold on;
plot(us, ys_liniar, 'r--', 'LineWidth', 1.5);
grid on;
xlabel('Intrarea de echilibru u^* [Nm]');
ylabel('Iesirea de echilibru y^* = \theta^* [rad]');
title('Caracteristica statica: Sistem Neliniar vs. Liniarizat');
legend('Sistem Neliniar (trim)', 'Sistem Liniarizat', 'Location', 'best');