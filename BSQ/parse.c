/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: makdeniz@student.42istanbul.com.tr         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 10:00:00 by kaaltint          #+#    #+#             */
/*   Updated: 2026/07/15 18:17:27 by makdeniz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

static int	valid_symbols(t_map *map)
{
	if (map->empty == map->obstacle || map->empty == map->full)
		return (0);
	if (map->obstacle == map->full)
		return (0);
	if (map->empty < 32 || map->empty > 126)
		return (0);
	if (map->obstacle < 32 || map->obstacle > 126)
		return (0);
	if (map->full < 32 || map->full > 126)
		return (0);
	return (1);
}

static int	read_header(char *text, t_map *map, int *start)
{
	int	len;

	len = 0;
	while (text[len] && text[len] != '\n')
		len++;
	if (text[len] != '\n')
		return (0);
	if (len < 4)
		return (0);
	map->rows = ft_atoi_n(text, len - 3);
	if (map->rows <= 0)
		return (0);
	map->empty = text[len - 3];
	map->obstacle = text[len - 2];
	map->full = text[len - 1];
	if (!valid_symbols(map))
		return (0);
	*start = len + 1;
	return (1);
}

static int	first_width(char *text, int start)
{
	int	width;

	width = 0;
	while (text[start + width] && text[start + width] != '\n')
		width++;
	if (width == 0 || text[start + width] != '\n')
		return (-1);
	return (width);
}

static int	copy_rows(char *text, int pos, t_map *map)
{
	int		r;
	int		c;
	char	ch;

	r = 0;
	while (r < map->rows)
	{
		c = 0;
		while (c < map->cols)
		{
			ch = text[pos++];
			if (ch != map->empty && ch != map->obstacle)
				return (0);
			map->cells[r * map->cols + c] = ch;
			c++;
		}
		if (text[pos++] != '\n')
			return (0);
		r++;
	}
	return (text[pos] == '\0');
}

int	parse_map(char *text, t_map *map)
{
	int	start;

	map->cells = NULL;
	if (!read_header(text, map, &start))
		return (0);
	map->cols = first_width(text, start);
	if (map->cols <= 0)
		return (0);
	map->cells = malloc(map->rows * map->cols);
	if (!map->cells)
		return (0);
	if (!copy_rows(text, start, map))
	{
		free_map(map);
		return (0);
	}
	return (1);
}
