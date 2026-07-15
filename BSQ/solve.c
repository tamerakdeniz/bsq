/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   solve.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: makdeniz@student.42istanbul.com.tr         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 10:00:00 by kaaltint          #+#    #+#             */
/*   Updated: 2026/07/15 18:14:50 by makdeniz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

static void	update_best(t_square *best, int row, int col, int value)
{
	if (value > best->size)
	{
		best->size = value;
		best->row = row;
		best->col = col;
	}
}

static void	fill_square(t_map *map, t_square best)
{
	int	r;
	int	c;
	int	start_row;
	int	start_col;

	start_row = best.row - best.size + 1;
	start_col = best.col - best.size + 1;
	r = start_row;
	while (r <= best.row)
	{
		c = start_col;
		while (c <= best.col)
		{
			map->cells[r * map->cols + c] = map->full;
			c++;
		}
		r++;
	}
}

static int	cell_value(t_map *map, int *dp, int row, int col)
{
	int	index;

	index = row * map->cols + col;
	if (map->cells[index] == map->obstacle)
		return (0);
	if (row == 0 || col == 0)
		return (1);
	return (min3(dp[index - 1], dp[index - map->cols],
			dp[index - map->cols - 1]) + 1);
}

static void	scan_map(t_map *map, int *dp, t_square *best)
{
	int	row;
	int	col;
	int	index;

	row = 0;
	while (row < map->rows)
	{
		col = 0;
		while (col < map->cols)
		{
			index = row * map->cols + col;
			dp[index] = cell_value(map, dp, row, col);
			update_best(best, row, col, dp[index]);
			col++;
		}
		row++;
	}
}

void	solve_map(t_map *map)
{
	int			*dp;
	t_square	best;

	dp = malloc(sizeof(int) * map->rows * map->cols);
	if (!dp)
		return ;
	best.size = 0;
	best.row = 0;
	best.col = 0;
	scan_map(map, dp, &best);
	fill_square(map, best);
	free(dp);
}
