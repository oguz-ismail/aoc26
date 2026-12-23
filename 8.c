#include <stdio.h>
#include <string.h>
#include <math.h>

static char seed[020];
static int slen, len;

static void
pw(long long start) {
	long long i, j, n;
	for (i = 0; i < len; i++) {
		for (j = start+i; j > slen; j = n + (slen + n*(n+1)/2)-j)
			for (n = sqrt(2*(j-slen)); n*(n+1)/2 < j-slen; n++);
		putchar(seed[j-1]);
	}
	putchar('\n');
}

int
main(void) {
	int start;
	scanf("Seed: %s ", seed);
	scanf("Password start: %d ", &start);
	scanf("Password length: %d ", &len);
	slen = strlen(seed);
	pw(start);
	pw(100000000000000+start);
}
