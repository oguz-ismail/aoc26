#include <stdio.h>

#define I(x, y) ((y)*(w+1) + (x))
int
main(void) {
	static char g[0x8000];
	int n, w, h, x, y, dx, dy;
	long long ag, au;
	n = fread(g, 1, sizeof g, stdin);
	for (w = 0; g[w] != '\n'; w++);
	h = n/(w+1);
	ag = au = 0;
	for (y = 0; y < h-1; y++)
	 for (x = 0; x < w-1; x++)
	  if (g[I(x, y)] == '#')
	   for (dy = 0; dy <= y; dy++)
	    for (dx = 1; x+dx+dy < w && y+dx < h; dx++)
	     if (g[I(x+dx, y-dy)] == '#'
	      && g[I(x+dy, y+dx)] == '#'
	      && g[I(x+dx+dy, y+dx-dy)] == '#') {
			au++;
			ag += !dy;
	     }
	printf("%lld\n%lld\n", ag, au);
}
