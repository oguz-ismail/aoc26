#include <stdio.h>
#include <string.h>

static char pcb[0x8000];
static int n, w;
static int di[4] = {[1] = -1, [3] = 1};
static int end[sizeof pcb];

static const char *fit = "...7.|J..F-.L...";

static int
ctx(int i, int *msk, int *aux) {
	static const int lnk[][4] = {
		['|'] = {1, 0, 1, 0}, ['-'] = {0, 1, 0, 1},
		['F'] = {0, 1, 1, 0}, ['7'] = {0, 0, 1, 1},
		['L'] = {1, 1, 0, 0}, ['J'] = {1, 0, 0, 1},
	};
	int pop = 0, dir, j;
	*msk = *aux = 0;
	for (dir = 0; dir < 4; dir++) {
		j = i+di[dir];
		if (j >= 0 && j < n) {
			if (pcb[j] == '.') {
				*aux |= 1 << dir;
			}
			else if (lnk[pcb[j]][dir]) {
				*msk |= 1 << dir;
				pop++;
			}
		}
	}
	return pop;
}

static int
ends(void) {
	int c = 0, i;
	for (i = 0; i < n; i++)
		c += end[i] != i;
	return c;
}

static int
repair(int i) {
	int msk, aux, dir, endj, endk, j, k;
	for (; i < n && pcb[i] != '.'; i++);
	if (i == n)
		return ends() == 2;
	switch (ctx(i, &msk, &aux)) {
	case 0:
		if ((pcb[i] = fit[msk|aux]) != '.' && repair(i+1))
			return 1;
		break;
	case 1:
		for (dir = 0; (msk >> dir) > 1; dir++);
		j = i+di[dir];
		for (k = 0; fit[k]; k++)
			if (fit[k] != '.' && (k&msk) && (k&(msk|aux)) == k) {
				pcb[i] = fit[k];
				endj = end[j];
				end[j] = j;
				end[i] = endj;
				end[endj] = i;
				if (repair(i+1))
					return 1;
				end[i] = i;
				end[endj] = j;
				end[j] = endj;
			}
		break;
	case 2:
		pcb[i] = fit[msk];
		for (dir = 0; !(msk & (1 << dir)); dir++);
		j = i+di[dir];
		for (dir++; !(msk & (1 << dir)); dir++);
		k = i+di[dir];
		if (end[j] == k) {
			if (!memchr(&pcb[i], '.', n-i) && ends() == 2)
				return 1;
		}
		else {
			endj = end[j];
			endk = end[k];
			end[j] = j;
			end[k] = k;
			end[endj] = endk;
			end[endk] = endj;
			if (repair(i+1))
				return 1;
			end[endj] = j;
			end[j] = endj;
			end[endk] = k;
			end[k] = endk;
		}
	}
	pcb[i] = '.';
	return 0;
}

static void
traverse(int i, int dir) {
	static const int tr[][4] = {
		['|'] = { 0, -1,  2, -1}, ['-'] = {-1,  1, -1, 3},
		['F'] = {-1,  0,  3, -1}, ['7'] = {-1, -1,  1, 0},
		['L'] = { 3,  2, -1, -1}, ['J'] = { 1, -1, -1, 2},
	};
	int j;
	if (end[i] != i)
		return;
	for (j = i; ; j += di[dir]) {
		dir = tr[pcb[j]][dir];
		if (pcb[j+di[dir]] == '.')
			break;
	}
	end[i] = j;
	end[j] = i;
}

static long long
t(void) {
	static const int base[] = {
		['|'] = 2, ['-'] =  3, ['F'] =  5,
		['7'] = 7, ['L'] = 11, ['J'] = 13,
	};
	long long sum = 0;
	int i;
	for (i = 0; i < n; i++)
		sum += (1 + i/w + (i%w)*1000) * base[pcb[i]];
	return sum;
}

int
main(void) {
	int ded, cont, msk, aux, dir, i, j;
	n = fread(pcb, 1, sizeof pcb, stdin);
	for (w = 0; pcb[w++] != '\n'; );
	di[2] = -(di[0] = w);
	ded = 0;
	do {
		cont = 0;
		for (i = 0; i < n; i++)
			if (pcb[i] == '.') {
				ctx(i, &msk, &aux);
				cont |= (pcb[i] = fit[msk|(aux&ded)]) != '.';
			}
		ded = ~ded;
	}
	while (cont);
	printf("%lld\n", t());
	for (i = 0; i < n; i++)
		end[i] = i;
	for (i = 0; i < n; i++)
		if (pcb[i] == '.' && ctx(i, &msk, &aux) == 1) {
			for (dir = 0; (msk >> dir) > 1; dir++);
			traverse(i+di[dir], dir);
		}
	repair(0);
	printf("%lld\n", t());
}
