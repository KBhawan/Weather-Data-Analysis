set xlabel 'Years'
set xlabel font ",15"
set ylabel font ",15"
set ylabel 'Yearly Average (°C)'
set title 'Temperatures between 1850 - 2015'
set title font ",15"
plot "Q11_file.txt" using 1:2 index 0 \
title 'Average Land Temperature' with l, \
"Q11_file.txt" using 1:2 index 1 \
title 'Land and Ocean Temperature' with l, \
