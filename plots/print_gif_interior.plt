set terminal gif animate delay 10
set output 'orbitas_interiores.gif'

set ticslevel 0

set xrange[-2:2]
set yrange[-2:2]
set zrange[-0.8:0.8]

do for[i=1:365]{
	# Plot the title
    set title sprintf("Día: %.0f", i)

	# Plot the orbits
	splot "../results/evolution_1.txt" u 2:3:4 every ::(i-1)::(i-1) with points ps 1 pt 1 lc 1 t 'Sol',\
		"../results/evolution_1.txt" u 5:6:7 every ::(i-1)::(i-1) with points ps 1 pt 2 lc 2 t 'Mercurio',\
		"../results/evolution_1.txt" u 8:9:10 every ::(i-1)::(i-1) with points ps 1 pt 3 lc 3 t 'Venus',\
		"../results/evolution_1.txt" u 11:12:13 every ::(i-1)::(i-1) with points ps 1 pt 4 lc 4 t 'Tierra',\
		"../results/evolution_1.txt" u 14:15:16 every ::(i-1)::(i-1) with points ps 1 pt 5 lc 5 t 'Marte',\
		"../results/evolution_1.txt" u 2:3:4 every ::0::(i-1) with lines lc 1 t '',\
		"../results/evolution_1.txt" u 5:6:7 every ::0::(i-1) with lines lc 2 t '',\
		"../results/evolution_1.txt" u 8:9:10 every ::0::(i-1) with lines lc 3 t '',\
		"../results/evolution_1.txt" u 11:12:13 every ::0::(i-1) with lines lc 4 t '',\
		"../results/evolution_1.txt" u 14:15:16 every ::0::(i-1) with lines lc 5 t ''
}



