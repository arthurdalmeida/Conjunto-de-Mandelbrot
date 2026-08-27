mandelbrot: main.c
	cc main.c -o mandelbrot

clean:
	rm -f mandelbrot

.PHONY: clean