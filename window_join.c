#include <stdio.h>

#define MAX 10000

unsigned long long gcd(unsigned long long x, unsigned long long y)
{
	if (y == 0)
		return x;
	return gcd(y, x % y);
}

unsigned long long lcm(unsigned long long x, unsigned long long y)
{
	return (x / gcd(x, y)) * y;
}

int main(void)
{
	unsigned long long window;
	unsigned long vec_t[MAX], vec_x[MAX];
	unsigned long long i, y, z;
	unsigned long long t, x;
	scanf("%llu", &window);
	i = 0;
	while (scanf("%llu %llu", &t, &x) && (t != 0 || x != 0)) {
		vec_t[i] = t;
		vec_x[i] = x;
		i++;
	}
	for (y = 0; y < i; y++) {
		for (z = y + 1; z < i; z++) {
			if (vec_t[z] - vec_t[y] <= window) {
				printf("%llu ", lcm(vec_x[y], vec_x[z]));
				printf("%llu\n", gcd(vec_x[y], vec_x[z]));
			}   else    {
				z = i;
			}
		}
	}
	return 0;
}
