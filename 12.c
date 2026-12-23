#include <stdio.h>
#include <string.h>

static int w, a, di[4] = {1, 0, -1}, exit[4];
typedef long long costm[0x80][4][4];
static costm cost, tmp;

static void
mundane(int c, const char *g, int entr, int previ, int i, long long n) {
	int d, j;
	if (n) {
		for (d = 0; d < 4; d++)
			if (i == exit[d])
				break;
		if (d < 4) {
			cost[c][entr][d] = n+1;
			return;
		}
	}
	for (d = 0; d < 4; d++) {
		j = i+di[d];
		if (j != previ && j >= 0 && j < a && g[j] == '.')
			mundane(c, g, entr, i, j, n+1);
	}
}

static void
recursive(int c, const char *g, int entr, int prevd, int i, long long n) {
	int d;
	long long dn;
	if (i < 0 || i >= a || g[i] == '\n') {
		tmp[c][entr][prevd] = n;
		return;
	}
	for (d = 0; d < 4; d++)
		if ((dn = cost[g[i]][prevd^2][d]))
			recursive(c, g, entr, d, i+di[d], n+dn);
}

int
main(void) {
	static char s[0x8000];
	int n, h, d, i, j;
	n = fread(s, 1, sizeof s, stdin);
	for (w = 0; s[11 + w++] != '\n'; );
	for (h = 1; s[11 + h*w] != '\n'; h++);
	a = h*w;
	di[3] = -(di[1] = w);
	exit[0] = (exit[2] = h/2 * w) + w-2;
	exit[1] = (exit[3] = (w-1)/2) + (h-1)*w;
	for (i = 6; i < n; i += 14 + 2*a)
		for (d = 0; d < 4; d++)
			mundane(s[i], &s[i+6+a], d, -1, exit[d], 0);
	for (j = 0; j < 9; j++) {
		for (i = 6; i < n; i += 14 + 2*a)
			for (d = 0; d < 4; d++)
				recursive(s[i], &s[i+5], d, d^2, exit[d], 0);
		memcpy(cost, tmp, sizeof tmp);
	}
	printf("%lld\n", cost['T'][0][2]-1);
}
