reset

set terminal wxt size 1000,800

set view 60, 30
set view equal xyz
set ticslevel 0

set hidden3d nooffset

set linetype 1 lc rgb "#FF0000" pt 7 ps 0.8
set linetype 2 lc rgb "#AAAAAA" lw 0.8
set linetype 3 lc rgb "#0000FF" lw 2.0

set parametric
set angles degrees
set urange [0:360]
set vrange [-90:90]
set isosamples 72, 36

fx(u,v) = cos(u)*cos(v)
fy(u,v) = sin(u)*cos(v)
fz(v)   = sin(v)

splot \
    'track.dat' using 1:2:3 with points ls 1 title "траектория", \
    fx(u,v), fy(u,v), fz(v) with lines ls 2 title "Земля", \
    cos(u)*cos(0), sin(u)*cos(0), sin(0) with lines ls 3 title "экватор", \
    cos(0)*cos(v), sin(0)*cos(v), sin(v) with lines ls 3 title "нулевой меридиан"

pause mouse close
