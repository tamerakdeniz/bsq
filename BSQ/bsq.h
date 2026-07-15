/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bsq.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: makdeniz@student.42istanbul.com.tr         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 10:00:00 by kaaltint          #+#    #+#             */
/*   Updated: 2026/07/15 18:15:17 by makdeniz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BSQ_H
# define BSQ_H

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>

typedef struct s_map
{
	int		rows;
	int		cols;
	char	empty;
	char	obstacle;
	char	full;
	char	*cells;
}	t_map;

typedef struct s_square
{
	int	row;
	int	col;
	int	size;
}	t_square;

int		read_all(int fd, char **text);
int		parse_map(char *text, t_map *map);
void	solve_map(t_map *map);
void	print_map(t_map *map);
void	free_map(t_map *map);
void	put_error(void);
int		ft_atoi_n(char *str, int len);
int		min3(int a, int b, int c);

#endif
