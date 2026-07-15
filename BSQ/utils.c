/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: makdeniz@student.42istanbul.com.tr         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 10:00:00 by kaaltint          #+#    #+#             */
/*   Updated: 2026/07/15 18:14:52 by makdeniz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

void	put_error(void)
{
	write(2, "map error\n", 10);
}

int	ft_atoi_n(char *str, int len)
{
	long	number;
	int		i;

	number = 0;
	i = 0;
	if (len <= 0)
		return (-1);
	while (i < len)
	{
		if (str[i] < '0' || str[i] > '9')
			return (-1);
		number = number * 10 + str[i] - '0';
		if (number > 2147483647)
			return (-1);
		i++;
	}
	return ((int)number);
}

int	min3(int a, int b, int c)
{
	int	min;

	min = a;
	if (b < min)
		min = b;
	if (c < min)
		min = c;
	return (min);
}

void	free_map(t_map *map)
{
	free(map->cells);
	map->cells = NULL;
}
