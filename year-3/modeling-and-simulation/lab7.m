clc, clear, close all
u01 = 0.3;
u02 = 1.7;
u03 = 0.05;

t = linspace(0,100,1000);
u = 0.1.*double(t<20) + 1.9.*double(t>=20&t<60)+0.4*double(t>=60);

mdl = 'pendul_pin';
[xst1, ust1, yst1, ~] = trim(mdl, [], u01, [],[],1,[]);
[xst2, ust2, yst2, ~] = trim(mdl, [], u02, [],[],1,[]);

[A1, B1, C1, D1]= linmod(mdl, xst1, ust1);
[A2, B2, C2, D2]= linmod(mdl, xst2, ust2);

sel = 1.*double(t<20) + 2.*double(t>=20&t<60)+1*double(t>=60);

simin = timeseries(u, t);
sigma = timeseries(sel, t);