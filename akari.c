#include <stdio.h>

#define MAX 50

char grid[MAX][MAX];
int n, m;

int is_black_cell(char c)
{
	if (c == '#' || (c >= '0' && c <= '4'))
		return 1;
	else
		return 0;
}

void light_from_bulb(char g[MAX][MAX], int i, int j)
{
	/*i = current row and j = current column*/
	int mr, mc; /*mr = moving row and mc = moving column*/
	/*up*/
	for (mr = i - 1; mr >= 0; mr--) {
		if (is_black_cell(g[mr][j]) != 0)
			break;
		if (g[mr][j] == '-')
			g[mr][j] = 'x';
	}
	/*down*/
	for (mr = i + 1; mr < n ; mr++) {
		if (is_black_cell(g[mr][j]) != 0)
			break;
		if (g[mr][j] == '-')
			g[mr][j] = 'x';
	}
	/*left*/
	for (mc = j - 1; mc >= 0 ; mc--) {
		if (is_black_cell(g[i][mc]) != 0)
			break;
		if (g[i][mc] == '-')
			g[i][mc] = 'x';
	}
	/*right*/
	for (mc = j + 1; mc < m ; mc++) {
		if (is_black_cell(g[i][mc]) != 0)
			break;
		if (g[i][mc] == '-')
			g[i][mc] = 'x';
	}
}

int count_adjacent_bulbs(char g[MAX][MAX], int i, int j)
{
	/*i = current row and j = current column*/
	int numar = 0;
	/*up*/
	if (i - 1 >= 0 && g[i - 1][j] == 'L')
		numar++;
	/*down*/
	if (i + 1 < n && g[i + 1][j] == 'L')
		numar++;
	/*left*/
	if (j - 1 >= 0 && g[i][j - 1] == 'L')
		numar++;
	/*right*/
	if (j + 1 < m && g[i][j + 1] == 'L')
		numar++;
	return numar;
}

int check_bulbs_same_line(char g[MAX][MAX])
{
	int i, j; /*i = current row and j = current column*/
	int mr, mc; /*mr = moving row and mc = moving column*/
	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			if (g[i][j] != 'L')
				continue;
			/*up*/
			for (mr = i - 1; mr >= 0; mr--) {
				if (is_black_cell(g[mr][j]) != 0)
					break;
				if (g[mr][j] == 'L')
					return 0;
			}
			/*down*/
			for (mr = i + 1; mr < n ; mr++) {
				if (is_black_cell(g[mr][j]) != 0)
					break;
				if (g[mr][j] == 'L')
					return 0;
			}
			/*left*/
			for (mc = j - 1; mc >= 0 ; mc--) {
				if (is_black_cell(g[i][mc]) != 0)
					break;
				if (g[i][mc] == 'L')
					return 0;
			}
			/*right*/
			for (mc = j + 1; mc < m ; mc++) {
				if (is_black_cell(g[i][mc]) != 0)
					break;
				if (g[i][mc] == 'L')
					return 0;
			}
		}
	}
	return 1;
}

int check_numbered_black_cells(char g[MAX][MAX])
{
	int i, j; /*i = current row and j = current column*/
	int mr, mc; /*mr = moving row and mc = moving column*/
	int needed; /*number of bulbs needed to respect the numbered cell rule*/
	int bulb_count; /*how many bulbs the numbered cell has*/
	int potential_cells; /*cells adj to the black cell where we could place a bulb*/
	/*adj = adjacent*/
	int lit_grid[MAX][MAX] = {0};
	/*we see which cells are lit or not*/
	/*and we also mark the black cells and the bulbs*/
	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			if (g[i][j] == 'L') {
				lit_grid[i][j] = 1;
				for (mr = i - 1; mr >= 0; mr--) {
					if (is_black_cell(g[mr][j]) != 0)
						break;
					lit_grid[mr][j] = 1;
				}
				for (mr = i + 1; mr < n; mr++) {
					if (is_black_cell(g[mr][j]) != 0)
						break;
					lit_grid[mr][j] = 1;
				}
				for (mc = j - 1; mc >= 0; mc--) {
					if (is_black_cell(g[i][mc]) != 0)
						break;
					lit_grid[i][mc] = 1;
				}
				for (mc = j + 1; mc < m; mc++) {
					if (is_black_cell(g[i][mc]) != 0)
						break;
					lit_grid[i][mc] = 1;
				}
			}
		}
	}
	for (i = 0; i < n; i++) {
		for (j = 0 ; j < m; j++) {
			if (g[i][j] < '0' || g[i][j] > '4')
				continue;
			needed = g[i][j] - '0';
			bulb_count = count_adjacent_bulbs(g, i, j);
			if (needed == 0) {
				if (bulb_count != 0)
					return 0;
			} else {
				if (bulb_count > needed)
					return 0;
				if (bulb_count < needed) {
					potential_cells = 0;
					mr = i - 1;
					if (mr >= 0 && g[mr][j] == '-' && lit_grid[mr][j] == 0)
						potential_cells++;
					mr = i + 1;
					if (mr < n && g[mr][j] == '-' && lit_grid[mr][j] == 0)
						potential_cells++;
					mc = j - 1;
					if (mc >= 0 && g[i][mc] == '-' && lit_grid[i][mc] == 0)
						potential_cells++;
					mc = j + 1;
					if (mc < m && g[i][mc] == '-' && lit_grid[i][mc] == 0)
						potential_cells++;
					if (potential_cells < (needed - bulb_count))
						return 0;
				}
			}
		}
	}
	return 1;
}

int valid_solution(char g[MAX][MAX])
{
	if (check_bulbs_same_line(g) == 0)
		return 0;
	if (check_numbered_black_cells(g) == 0)
		return 0;
	return 1;
}

void light_black_cell_neighbors(int i, int j)
{
	if (i - 1 >= 0 && grid[i - 1][j] == '-')
		grid[i - 1][j] = 'x';
	if (i + 1 < n && grid[i + 1][j] == '-')
		grid[i + 1][j] = 'x';
	if (j - 1 >= 0 && grid[i][j - 1] == '-')
		grid[i][j - 1] = 'x';
	if (j + 1 < m && grid[i][j + 1] == '-')
		grid[i][j + 1] = 'x';
}

int main(void)
{
	int option;
	int i, j;
	int needed;
	/*the number of bulbs needed to respect the numbered cell rule*/
	int bulb_count; /*how many bulbs the numbered cell has*/
	scanf("%d %d %d", &option, &n, &m);
	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			scanf(" %c", &grid[i][j]);
		}
	}
	if (option == 1) {
		for (i = 0; i < n; i++) {
			for (j = 0; j < m; j++) {
				if (grid[i][j] == 'L')
					light_from_bulb(grid, i, j);
			}
		}
		for (i = 0; i < n; i++) {
			for (j = 0 ; j < m; j++) {
				if (grid[i][j] >= '0' && grid[i][j] <= '4') {
					needed = grid[i][j] - '0';
					bulb_count = count_adjacent_bulbs(grid, i, j);
					if (bulb_count == needed)
						light_black_cell_neighbors(i, j);
				}
			}
		}
		for (i = 0; i < n; i++) {
			for (j = 0; j < m; j++) {
				printf("%c ", grid[i][j]);
			}
			printf("\n");
		}
	} else {
		if (valid_solution(grid) == 1)
			printf("ichi");
		else
			printf("zero");
	}
	return 0;
}
