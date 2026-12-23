#include <stdio.h>

#define S 0x30
static int conn[S*S][4], x[S*S], y[S*S];

static void
detach(int id1) {
	int id3, i, j, k;
	for (i = 0; i < 4 && (id3 = conn[id1][i]); i++) {
		for (j = 0; conn[id3][j] != id1; j++);
		for (k = j; k < 3 && conn[id3][k+1]; k++);
		conn[id3][j] = conn[id3][k];
		conn[id3][k] = 0;
		conn[id1][i] = 0;
	}
}

int
main(void) {
	int id1, id2, id3, q[S], n, ag, i, j, k;
	while (scanf("%d", &id1) == 1) {
		for (i = 0; conn[id1][i]; i++);
		for (; getchar() != '\n'; i++) {
			scanf("%d", &id3);
			for (j = 0; conn[id3][j]; j++);
			conn[id1][i] = id3;
			conn[id3][j] = id1;
		}
	}
	for (id1 = 1; conn[id1][2]; id1++);
	x[id1] = y[id1] = 1;
	x[conn[id1][0]] = y[conn[id1][1]] = 1;
	x[conn[id1][1]] = y[conn[id1][0]] = 2;
	q[0] = conn[id1][0];
	q[1] = conn[id1][1];
	n = 2;
	detach(id1);
	ag = 0;
	while (!ag || !(x[1]) || !(x[2]) || !(x[2026])) {
		id1 = q[0];
		id2 = q[1];
		id3 = conn[id1][0];
		if (id3 == conn[id2][0] || id3 == conn[id2][1])
			id3 = conn[id1][1];
		if (id3) {
			x[id3] = x[id1]+1;
			y[id3] = y[id1];
		}
		else if (!ag) {
			ag = q[n/2];
		}
		k = 0;
		for (i = 0; i < n; i++) {
			id1 = q[i];
			id2 = conn[id1][conn[id1][0] == id3 ? 1 : 0];
			x[id2] = x[id1];
			y[id2] = y[id1]+1;
			detach(id1);
			if (id3)
				q[k++] = id3;
			id3 = id2;
		}
		if (conn[id3][1])
			q[k++] = id3;
		n = k;
	}
#define SWAP(x, y) do { x ^= y; y ^= x; x ^= y; } while (0)
	if (x[1]-x[2] != 47-29 && x[2]-x[1] != 47-29) {
		SWAP(x[1], y[1]);
		SWAP(x[2], y[2]);
		SWAP(x[2026], y[2026]);
	}
	printf("%d\n%d,%d\n", ag,
		(x[1]-47 == x[2]-29 ? 1 : -1)*(x[2026]-x[1]) + 47,
		(y[1]-30 == y[2]-59 ? 1 : -1)*(y[2026]-y[1]) + 30);
}
