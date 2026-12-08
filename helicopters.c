#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 1001

int n, m;
int a[MAX][MAX];
int total_squares, affected_squares;
int k;

void swap(int *a, int *b)
{
	int copy;
	copy = *a;
	*a = *b;
	*b = copy;
}

/*adds the square to the total count and checks if it is in the shadow*/
void check_shadow(int r, int c)
{
	total_squares++;
	if (a[r][c] == 0)
		affected_squares++;
}

int main(void)
{
	int idx, i, j;
	int r1, c1, r2, c2, s;
	int dr, dc; /*difference on rows and on columns*/
	int L; /*length of the triangle's leg*/
	int r, c; /*row and column of the cell we are checking*/
	int X = 0; /*helicopters that don't affect any square*/
	int Y = 0; /*helicopters that landed wrong*/
	int list_Y[800]; /*list of the helicopters that landed wrong*/
	int ii, jj;
	scanf("%d %d", &n, &m);
	for (i = 1; i <= n; i++) {
		for (j = 1; j <= m; j++)
			scanf("%d", &a[i][j]);
	}
	scanf("%d", &k);
	for (idx = 1; idx <= k; idx++) {
		scanf("%d %d %d %d %d", &r1, &c1, &r2, &c2, &s);
		if (r1 > r2) {
			swap(&r1, &r2);
			swap(&c1, &c2);
		}
		dr = r2 - r1;
		dc = c2 - c1;
		if ((abs(dr) != abs(dc)) || (dr == 0 || dc == 0)) {
			printf("Helicopter %d is not positioned correctly!\n", idx);
			continue;
		}
		L = abs(dr);
		total_squares = 0;
		affected_squares = 0;
		if (s == 1) {
			if (c1 < c2) {
				for (ii = 0; ii <= L; ii++) {
					for (jj = L; jj >= ii; jj--) {
						r = r1 + ii;
						c = c1 + jj;
						check_shadow(r, c);					}
				}
			} else {
				for (ii = 0; ii <= L; ii++) {
					for (jj = L; jj >= ii; jj--) {
						r = r1 + ii;
						c = c1 - jj;
						check_shadow(r, c);
					}
				}
			}
		} else {
			if (c1 < c2) {
				for (ii = 0; ii <= L; ii++) {
					for (jj = 0; jj <= ii; jj++) {
						r = r1 + ii;
						c = c1 + jj;
						check_shadow(r, c);
					}
				}
			} else {
				for (ii = 0; ii <= L; ii++) {
					for (jj = 0; jj <= ii; jj++) {
						r = r1 + ii;
						c = c1 - jj;
						check_shadow(r, c);
					}
				}
			}
		}
		if (affected_squares == 0)
			X++;
		if (affected_squares > total_squares / 2) {
			list_Y[Y] = idx;
			Y++;
		}
	}
	printf("%d\n", X);
	printf("%d\n", Y);
	for (i = 0; i < Y; i++)
		printf("%d ", list_Y[i]);
	printf("\n");
	return 0;
}
