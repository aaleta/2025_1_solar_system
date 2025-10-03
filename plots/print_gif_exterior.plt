set terminal gif animate delay 10
set output 'orbitas_exteriores.gif'

set ticslevel 0

set xrange[-50:50]
set yrange[-50:50]
set zrange[-16:16]

do for[i=1:248]{
	# Plot the title
    set title sprintf("Año: %.0f", i)

	# Plot the orbits
	splot "../results/evolution_2.txt" u 2:3:4 every ::(i-1)::(i-1) with points ps 1 pt 1 lc 1 t 'Sol',\
		"../results/evolution_2.txt" u 5:6:7 every ::(i-1)::(i-1) with points ps 1 pt 2 lc 2 t 'Mercurio',\
		"../results/evolution_2.txt" u 8:9:10 every ::(i-1)::(i-1) with points ps 1 pt 3 lc 3 t 'Venus',\
		"../results/evolution_2.txt" u 11:12:13 every ::(i-1)::(i-1) with points ps 1 pt 4 lc 4 t 'Tierra',\
		"../results/evolution_2.txt" u 14:15:16 every ::(i-1)::(i-1) with points ps 1 pt 5 lc 5 t 'Marte',\
		"../results/evolution_2.txt" u 17:18:19 every ::(i-1)::(i-1) with points ps 1 pt 6 lc 6 t 'Jupiter',\
		"../results/evolution_2.txt" u 20:21:22 every ::(i-1)::(i-1) with points ps 1 pt 7 lc 7 t 'Saturno',\
		"../results/evolution_2.txt" u 23:24:25 every ::(i-1)::(i-1) with points ps 1 pt 8 lc 8 t 'Urano',\
		"../results/evolution_2.txt" u 26:27:28 every ::(i-1)::(i-1) with points ps 1 pt 9 lc 9 t 'Neptuno',\
		"../results/evolution_2.txt" u 29:30:31 every ::(i-1)::(i-1) with points ps 1 pt 10 lc 10 t 'Pluton',\
		"../results/evolution_2.txt" u 2:3:4 every ::0::(i-1) with lines lc 1 t '',\
		"../results/evolution_2.txt" u 5:6:7 every ::0::(i-1) with lines lc 2 t '',\
		"../results/evolution_2.txt" u 8:9:10 every ::0::(i-1) with lines lc 3 t '',\
		"../results/evolution_2.txt" u 11:12:13 every ::0::(i-1) with lines lc 4 t '',\
		"../results/evolution_2.txt" u 14:15:16 every ::0::(i-1) with lines lc 5 t '',\
		"../results/evolution_2.txt" u 17:18:19 every ::0::(i-1) with lines lc 6 t '',\
		"../results/evolution_2.txt" u 20:21:22 every ::0::(i-1) with lines lc 7 t '',\
		"../results/evolution_2.txt" u 23:24:25 every ::0::(i-1) with lines lc 8 t '',\
		"../results/evolution_2.txt" u 26:27:28 every ::0::(i-1) with lines lc 9 t '',\
		"../results/evolution_2.txt" u 29:30:31 every ::0::(i-1) with lines lc 10 t ''
}



