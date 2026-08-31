mandelbrot: main.c
	cc main.c -fopenmp -o mandelbrot

clean:
	rm -f mandelbrot

.PHONY: clean