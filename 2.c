#include <stdio.h>
char *gets(char *);

int
main(void) {
	static const int idx[] = {
		['r'] = 0, ['o'] = 1, ['y'] = 2,
		['g'] = 3, ['b'] = 4, ['v'] = 5
	};
	static char buf[0x500];
	static int cnt[6];
	int cur, next, d, i, k;
	gets(buf);
	d = 0;
	cur = idx['r'];
	for (i = 0; buf[i]; i++) {
		cnt[next = idx[buf[i]]]++;
		d += next > cur ? next-cur : 6-cur + next;
		cur = next;
	}
	printf("%d\n", d);
	d = 0;
	cur = idx['r'];
	for (; ; ) {
		d += cnt[cur]*6;
		cnt[cur] = 0;
		for (k = 5; k > 0; k--)
			if (cnt[(cur+k)%6])
				break;
		if (!k)
			break;
		d += k;
		cnt[cur = (cur+k)%6]--;
	}
	printf("%d\n", d);
}
