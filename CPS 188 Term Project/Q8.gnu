set xlabel 'Years'
set xlabel font ",15"
set ylabel font ",15"
set ylabel 'Yearly Average'
set title 'Temperatures between 1850 - 2015'
set title font ",15"
plot 'Q8_file.txt' using 1:2 index 0 \
title "Land Average Temperature" with l lw 2, \
'Q8_file.txt' using 1:2 index 1 \
title "Land Maximum Temperature" with l, \
'Q8_file.txt' using 1:2 index 2 \
title "Land Minimum Temperature" with l
