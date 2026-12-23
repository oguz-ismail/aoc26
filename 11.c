#include <stdio.h>
#include <string.h>

static struct ranges {
	long long a[0x40000];
	int n;
} *cur;

static int
find(long long x) {
	int l, r, m;
	for (l = -1, r = cur->n; r-l > 1; ) {
		m = (l+r)/2;
		if (x > cur->a[m])
			l = m;
		else
			r = m;
	}
	return r;
}

static void
mv(int src, int dst) {
	memmove(&cur->a[dst], &cur->a[src], (cur->n - src)*sizeof cur->a[0]);
	cur->n = dst + (cur->n - src);
}

static void
add(long long lo, long long hi) {
	int i, j;
	if (hi < lo)
		return add(hi, lo);
	i = find(lo);
	j = find(hi+1);
	if (i == j && i % 2) {
	}
	else if (i == j) {
		mv(i, i+2);
		cur->a[i] = lo;
		cur->a[i+1] = hi+1;
	}
	else if (i % 2 && j % 2) {
		cur->a[i] = cur->a[j];
		mv(j+1, i+1);
	}
	else if (i % 2) {
		cur->a[i] = hi+1;
		mv(j, i+1);
	}
	else if (j % 2) {
		cur->a[i] = lo;
		cur->a[i+1] = cur->a[j];
		mv(j+1, i+2);
	}
	else {
		cur->a[i] = lo;
		cur->a[i+1] = hi+1;
		mv(j, i+2);
	}
}

int
main(void) {
	static struct instr {
		long long x, y;
		int sign, branch, op;
	} a[0x100];
	static struct ranges buf1, buf2;
	long long acc, thld, lo, hi;
	struct instr *ip;
	int asc, c, i;
	struct ranges *prev, *tmp;
	acc = 2026;
	for (ip = a; scanf(" acc = ") != EOF; ip++) {
		if ((c = getchar()) == 'a') {
			scanf("cc + %lld", &ip->x);
			ip->sign = 1;
		}
		else {
			ungetc(c, stdin);
			scanf("%lld - acc", &ip->x);
			ip->sign = -1;
		}
		if ((ip->branch = getchar() == ' ')) {
			scanf("if acc ");
			ip->op = getchar();
			scanf(" %lld", &ip->y);
			if (ip->op == '<' ? (acc >= ip->y) : (acc <= ip->y))
				continue;
		}
		acc = ip->sign*acc + ip->x;
	}
	printf("%lld\n", acc);
	cur = &buf1;
	add(2026, 2026);
	prev = cur;
	cur = &buf2;
	while (ip-- > a) {
		cur->n = 0;
		thld = ip->sign*(ip->y + (ip->op == '<' ? -1 : 1)) + ip->x;
		asc = (ip->sign*ip->y + ip->x) < thld;
		for (i = 0; i < prev->n; i += 2) {
			lo = prev->a[i];
			hi = prev->a[i+1]-1;
			if (ip->branch) {
				if (ip->op == '<' ? (lo > ip->y) : (hi < ip->y))
					add(lo, hi);
				if (ip->y >= lo && ip->y <= hi) {
					if (ip->op == '<')
						add(ip->y, hi);
					else
						add(lo, ip->y);
				}
				if (asc && hi >= thld)
					add(ip->sign*((lo > thld ? lo : thld)-ip->x),
						ip->sign*(hi - ip->x));
				if (!asc && lo <= thld)
					add(ip->sign*(lo - ip->x),
						ip->sign*((hi < thld ? hi : thld)-ip->x));
			}
			else {
				add(ip->sign*(lo - ip->x), ip->sign*(hi - ip->x));
			}
		}
		tmp = prev;
		prev = cur;
		cur = tmp;
	}
	acc = 0;
	for (i = 0; i < prev->n; i += 2)
		acc += prev->a[i+1] - prev->a[i];
	printf("%lld\n", acc);
}
