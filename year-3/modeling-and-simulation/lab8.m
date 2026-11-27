s = tf('s');
sysc = 1/(s+1);
Te = 0.1;
sysd = c2d(sysc, Te, 'zoh');
tf(sysd);
sysd = ss(sysd);