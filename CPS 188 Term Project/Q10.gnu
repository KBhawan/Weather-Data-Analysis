set xlabel 'Months'	
set ylabel 'Average Temperature (°C)'
set xlabel font ",12"
set ylabel font ",12"
set yrange [ 0 : 17 ]
set ytics 2
set title 'Temperature between the Months in 2000 and 2015' 
set title font ",13"
plot "Q10_file.txt" using 0 : 2 : 3 with errorbars title 'Error Bars', \
"" using 0:2 with lines linecolor "#62b0zf" title 'Data Points'
