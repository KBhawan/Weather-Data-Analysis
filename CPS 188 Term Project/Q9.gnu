set style data histogram 
set style fill solid
set ylabel "Temperature (°C)" font ",15"
set title "Temperatures for Each Century"
set yrange [0:18]


set title "Average, Maximum, and Minimum Temperature" font ",13"
set key 
plot 'Q9_file.txt' using 2:xtic(1) index 0 linecolor "#a362cc" title '18th Century'\

set title "Average, Maximum, and Minimum Temperature" font ",13"
plot 'Q9_file.txt' using 2:xtic(1) index 1 linecolor "#62b0bf" title '19th Century'\

set title "Average, Maximum, and Minimum Temperature" font ",13"
plot 'Q9_file.txt' using 2:xtic(1) index 2 linecolor "#cc6265" title '20th Century'\

set title "Average, Maximum, and Minimum Temperature" font ",13"
plot 'Q9_file.txt' using 2:xtic(1) index 3 linecolor "#6dbd98" title '21st Century'\

