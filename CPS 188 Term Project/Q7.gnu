set xlabel 'Years'
set xlabel font ",15"
set ylabel font ",15"
set ylabel 'Yearly Average'
set yrange [6:10]
set title 'Temperatures between 19th and 20th Century'
set title font ",15"
plot 'Q7_file.txt' using 0:2 index 0 \
title "Average Land Temperature 19th Century" with l, \
'Q7_file.txt' using 0:2 index 1 \
title "Average Land Temperature 20th Century" with l, \
