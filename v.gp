reset

set terminal wxt size 1000,800

set xlabel "t, с"
set ylabel "v, м/с"
set grid

set style line 1 lc rgb "#FF0000" pt 7 ps 0.8 lw 2
set style line 2 lc rgb "#0000FF" lw 2

set samples 1000
plot 'v(t).dat' using 1:2 with points ls 1 title "v", \
     'v(t).dat' using 1:2 smooth csplines with lines ls 2 title "v(t)"

pause mouse close
