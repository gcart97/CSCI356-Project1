all: neo_clean neo_filter neo_stats neo_top

neo_clean: neo_clean.c
	gcc -O3 neo_clean.c -o neo_clean

neo_filter: neo_filter.c
	gcc -O3 neo_filter.c -o neo_filter

neo_stats: neo_stats.c
	gcc -O3 neo_stats.c -o neo_stats

neo_top: neo_top.c
	gcc -O3 neo_top.c -o neo_top

clean:
	rm -f neo_clean neo_filter neo_stats neo_top