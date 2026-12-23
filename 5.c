#include <stdio.h>

static struct {
	enum { CAT, MUL, DIV, GSUB, OCT, BKSP } type;
	int a, b;
} btn[0x10];
static int n, seen[10000];

static void
dd(int x, int d) {
	int i, l, r, p;
	seen[x] |= (d <= 3)<<1;
	if (d >= 3 && seen[x] & 1)
		return;
	seen[x] |= 1;
	for (i = 0; i < n; i++) {
		switch (btn[i].type) {
		case CAT:  r = x*10 + btn[i].a; break;
		case MUL:  r = x*btn[i].a; break;
		case DIV:  r = x/btn[i].a; break;
		case BKSP: r = x/10; break;
		case GSUB:
			r = 0;
			for (l = x, p = 1; ; p *= 10) {
				r += (l%10 == btn[i].a ? btn[i].b : l%10)*p;
				if (!(l /= 10))
					break;
			}
			break;
		case OCT:
			r = 0;
			for (l = x, p = 1; l; l /= 8, p *= 10)
				r += (l%8)*p;
		}
		if (r < sizeof seen/sizeof seen[0])
			dd(r, d+1);
	}
}

int
main(void) {
	int ag, au, c, i;
	while ((c = getchar()) != EOF)
		switch (c) {
		case ']': n++; break;
		case '*': btn[n].type = MUL;  scanf("%d", &btn[n].a); break;
		case '/': btn[n].type = DIV;  scanf("%d", &btn[n].a); break;
		case 'o': btn[n].type = OCT;  break;
		case 'b': btn[n].type = BKSP; break;
		default:
			if (c >= '0' && c <= '9') {
				ungetc(c, stdin);
				if (scanf("%d->%d", &btn[n].a, &btn[n].b) == 2)
					btn[n].type = GSUB;
				else
					btn[n].type = CAT;
			}
		}
	dd(0, 0);
	ag = au = 0;
	for (i = 0; i < sizeof seen/sizeof seen[0]; i++) {
		ag += (seen[i]/2)*i;
		au += (seen[i]%2)*i;
	}
	printf("%d\n%d\n", ag, au);
}
