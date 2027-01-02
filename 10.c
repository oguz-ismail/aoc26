#include <stdio.h>
#include <string.h>

#define LT(i, j) (q[i]->score < q[j]->score || \
		(q[i]->score == q[j]->score && q[i]->cost > q[j]->cost))

static char map[0x2000];
static int di[4] = {1, -1};
static int shelter[0x10], nbot;
static int dist[sizeof map];

static struct state {
	int bot[sizeof shelter/sizeof shelter[0]];
	int score, cost, skip;
} *q[0x10000];
static int n;
static struct state *seen[0x80000];

static long long ag = 1, au = 1;

static struct state *
state(void) {
	static struct state a[(sizeof seen/sizeof seen[0])/2];
	static int i;
	if (i >= sizeof a/sizeof a[0])
		i = 0;
	memset(&a[i], 0, sizeof a[i]);
	return &a[i++];
}

static struct state *
pop(void) {
	struct state *ret, *tmp;
	int i, l, r, min;
	do {
		ret = q[0];
		q[0] = q[--n];
		for (i = 0; ; i = min) {
			l = 2*i + 1;
			r = l+1;
			min = l < n && LT(l, i) ? l : i;
			min = r < n && LT(r, min) ? r : min;
			if (min == i)
				break;
			tmp = q[i];
			q[i] = q[min];
			q[min] = tmp;
		}
	}
	while (ret->skip);
	return ret;
}

static int
push(struct state *new) {
	unsigned h;
	int i, parent;
	struct state *tmp;
	h = 0;
	for (i = 0; i < nbot; i++)
		h = new->bot[i] + (h << 6) + (h << 16) - h; 
	for (; h %= sizeof seen/sizeof seen[0], seen[h]; h++) {
		for (i = 0; i < nbot; i++)
			if (seen[h]->bot[i] != new->bot[i])
				break;
		if (i == nbot) {
			if (new->cost < seen[h]->cost)
				seen[h]->skip = 1;
			else
				return 0;
		}
	}
	seen[h] = new;
	new->score = 0;
	for (i = 0; i < nbot; i++)
		if (new->score < dist[new->bot[i]])
			new->score = dist[new->bot[i]];
	new->score += new->cost;
	q[n++] = new;
	for (i = n-1; i > 0; i = parent) {
		parent = (i-1)/2;
		if (LT(parent, i))
			break;
		tmp = q[i];
		q[i] = q[parent];
		q[parent] = tmp;
	}
	return 1;
}

static void
bfs(int start) {
	static int q[sizeof map];
	int dir, h, t, i;
	q[0] = start;
	for (h = 0, t = 1; h < t; h++)
		for (dir = 0; dir < 4; dir++) {
			i = q[h]+di[dir];
			if (i != start && map[i] != '#' && !dist[i]) {
				dist[i] = dist[q[h]]+1;
				q[t++] = i;
			}
		}
}

static void
region(int start, int end) {
	int sum, i, j, k;
	struct state *old, *new;
	for (di[2] = 0; map[start+di[2]] != '\n'; di[2]++);
	di[2]++;
	di[3] = -di[2];
	new = state();
	nbot = j = 0;
	for (i = start; i < end; i++)
		switch (map[i]) {
		case '@': new->bot[nbot++] = i; break;
		case 'S': shelter[j++] = i; break;
		}
	new->cost = 0;
	sum = 0;
	for (i = 0; i < nbot; i++) {
		bfs(shelter[i]);
		sum += dist[new->bot[i]];
	}
	ag *= sum;
	n = 0;
	memset(seen, 0, sizeof seen);
	push(new);
	new = state();
	while (n > 0) {
		old = pop();
		if (old->cost == old->score) {
			au *= old->cost;
			break;
		}
		for (i = 0; i < 4; i++) {
			for (j = 0; j < nbot; j++) {
				k = old->bot[j];
				new->bot[j] = map[k+di[i]] != '#' ? k+di[i] : k;
			}
			new->cost = old->cost+1;
			if (push(new))
				new = state();
		}
	}
}

int
main(void) {
	int start, n, i;
	n = fread(map, 1, sizeof map, stdin);
	start = 0;
	for (i = 1; i < n; i++)
		if (map[i] == '\n' && map[i-1] == '\n') {
			region(start, i);
			start = i+1;
		}
	region(start, i);
	printf("%lld\n%lld\n", ag, au);
}
