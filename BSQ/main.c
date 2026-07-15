/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: makdeniz@student.42istanbul.com.tr         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 10:00:00 by kaaltint          #+#    #+#             */
/*   Updated: 2026/07/15 18:14:24 by makdeniz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

static void	process_fd(int fd)
{
	char	*text;
	t_map	map;

	map.cells = NULL;
	if (!read_all(fd, &text))
	{
		put_error();
		return ;
	}
	if (!parse_map(text, &map))
		put_error();
	else
	{
		solve_map(&map);
		print_map(&map);
		free_map(&map);
	}
	free(text);
}

static void	process_file(char *name)
{
	int	fd;

	fd = open(name, O_RDONLY);
	if (fd < 0)
	{
		put_error();
		return ;
	}
	process_fd(fd);
	close(fd);
}

int	main(int argc, char **argv)
{
	int	i;

	if (argc == 1)
		process_fd(0);
	else
	{
		i = 1;
		while (i < argc)
		{
			process_file(argv[i]);
			if (i + 1 < argc)
				write(1, "\n", 1);
			i++;
		}
	}
	return (0);
}
