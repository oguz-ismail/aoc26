#include <stdio.h>
#include <string.h>

#define S 0x400
typedef long long matrix[S][S];
static matrix m, denom;
static int nr, nc = 2, used[S];

static int
col(const char *s) {
	static struct {
		char s[8];
		int i;
	} a[2*S];
	int i;
	unsigned h = 0;
	for (i = 0; s[i]; i++)
		h = s[i] + (h << 6) + (h << 16) - h;
	for (; h %= sizeof a/sizeof a[0], a[h].i; h++)
		if (strcmp(a[h].s, s) == 0)
			return a[h].i;
	strcpy(a[h].s, s);
	return a[h].i = nc++;
}

static long long
gcd(long long a, long long b) {
	return b ? gcd(b, a%b) : a;
}

static void
canon(long long *a, long long *b) {
	long long d = gcd(*a, *b);
	*a /= d;
	*b /= d;
}

static void
scale(int r, int pc) {
	long long pn, pd;
	int c;
	pn = m[r][pc];
	pd = denom[r][pc];
	for (c = 0; c < nc; c++)
		if (m[r][c]) {
			m[r][c] *= pd;
			denom[r][c] *= pn;
			canon(&m[r][c], &denom[r][c]);
		}
}

static void
reduce(int r, int pr, int pc) {
	int c;
	long long pn, pd, fn, fd, d;
	pn = m[r][pc];
	pd = denom[r][pc];
	for (c = 0; c < nc; c++)
		if (m[pr][c]) {
			fn = m[pr][c]*pn;
			fd = denom[pr][c]*pd;
			canon(&fn, &fd);
			d = gcd(fd, denom[r][c]);
			m[r][c] *= fd/d;
			m[r][c] -= fn*(denom[r][c]/d);
			denom[r][c] *= fd/d;
			canon(&m[r][c], &denom[r][c]);
		}
}

static void
solve(void) {
	int r, c, pivot;
	for (r = 0; r < nr; r++)
		for (c = 0; c < nc; c++)
			denom[r][c] = 1;
	for (c = 2; c < nc; c++) {
		for (pivot = 0; pivot < nr; pivot++)
			if (!used[pivot] && m[pivot][c])
				break;
		if (pivot < nr) {
			scale(pivot, c);
			for (r = 0; r < nr; r++)
				if (r != pivot && m[r][c])
					reduce(r, pivot, c);
			used[pivot] = 1;
		}
	}
	for (r = 0; r < nr; r++)
		for (c = 0; c < nc; c++)
			m[r][c] /= denom[r][c];
}

static void
pos(const char *s) {
	int r, c;
	c = col(s);
	for (r = 0; r < nr; r++)
		if (m[r][c]) {
			printf("%lld,%lld\n", m[r][0], m[r][1]);
			break;
		}
}

int
main(void) {
	char buf[8];
	int c;
	for (; scanf("%s is ", buf) == 1; nr++)
		switch ((c = getchar())) {
		case 'a':
			m[nr][col(buf)] = 1;
			scanf("t %lld,%lld ", &m[nr][0], &m[nr][1]);
			break;
		default:
			m[nr][col(buf)] = 1;
			ungetc(c, stdin);
			scanf("%lld,%lld from %s ", &m[nr][0], &m[nr][1], buf);
			m[nr][col(buf)] = -1;
			break;
		case 'b':
			m[nr][col(buf)] = 2;
			scanf("etween %s and ", buf);
			m[nr][col(buf)] = -1;
			scanf("%s ", buf);
			m[nr][col(buf)] = -1;
		}
	solve();
	pos("SHOVEL");
	pos("X");
}
