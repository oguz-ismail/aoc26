#include <stdio.h>
char *gets(char *);

#define N 0x8000

static int
mincost(const char *bc, int n) {
	static int jmp[N];
	int i, j, k;
	k = 1;
	for (i = n-1; i >= 0; i--) {
		jmp[i] = i+k;
		k = bc[i] == '?' ? k+1 : 1;
	}
	for (k = 1; k < n; k++) {
		for (i = jmp[k-1]; i < n; i = jmp[i])
			for (j = i-k; j >= 0; j -= k)
				if (bc[j] != '?' && bc[j] != bc[i])
					goto mism;
		break;
mism:;
	}
	return k;
}

int
main(void) {
	static char bc[N];
	int ag, n, k;
	ag = 0;
	for (n = 0; gets(&bc[n]); n += k) {
		for (k = 0; bc[n+k]; k++);
		ag += mincost(&bc[n], k);
	}
	printf("%d\n%d\n", ag, mincost(bc, n));
}
