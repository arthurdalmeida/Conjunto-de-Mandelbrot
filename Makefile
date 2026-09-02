mandelbrot: main.c
	cc main.c -fopenmp -pthread -o mandelbrot

clean:
	rm -f mandelbrot

.PHONY: clean