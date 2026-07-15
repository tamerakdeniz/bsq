/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: makdeniz@student.42istanbul.com.tr         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 10:00:00 by kaaltint          #+#    #+#             */
/*   Updated: 2026/07/15 18:14:47 by makdeniz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

static char	*grow_buffer(char *old, int used, int capacity)
{
	char	*new_buffer;
	int		i;

	new_buffer = malloc(capacity);
	if (!new_buffer)
		return (NULL);
	i = 0;
	while (i < used)
	{
		new_buffer[i] = old[i];
		i++;
	}
	free(old);
	return (new_buffer);
}

static int	store_char(char **buffer, int *used, int *capacity, char c)
{
	char	*new_buffer;

	if (*used + 1 >= *capacity)
	{
		*capacity *= 2;
		new_buffer = grow_buffer(*buffer, *used, *capacity);
		if (!new_buffer)
			return (0);
		*buffer = new_buffer;
	}
	(*buffer)[*used] = c;
	(*used)++;
	return (1);
}

static int	read_loop(int fd, char **buffer, int *used, int *capacity)
{
	char	c;
	int		result;

	result = read(fd, &c, 1);
	while (result > 0)
	{
		if (!store_char(buffer, used, capacity, c))
			return (0);
		result = read(fd, &c, 1);
	}
	if (result < 0)
		return (0);
	return (1);
}

int	read_all(int fd, char **text)
{
	char	*buffer;
	int		used;
	int		capacity;

	used = 0;
	capacity = 1024;
	buffer = malloc(capacity);
	if (!buffer)
		return (0);
	if (!read_loop(fd, &buffer, &used, &capacity))
	{
		free(buffer);
		return (0);
	}
	buffer[used] = '\0';
	*text = buffer;
	return (1);
}
