/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parsing.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achowdhu <achowdhu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 14:25:20 by achowdhu          #+#    #+#             */
/*   Updated: 2025/08/17 15:04:55 by achowdhu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	count_lines(int fd)
{
	int		count;
	char	*line;
	char	*prev;

	count = 0;
	prev = NULL;
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		if (line[0] == '\n')
		{
			free(line);
			free(prev);
			return (-1);
		}
		free(prev);
		prev = line;
		count++;
	}
	if (prev && prev[ft_strlen(prev) - 1] == '\n')
		return (free(prev), -1);
	free(prev);
	return (count);
}

static int	validate_chars(char *line, int row, t_map *map)
{
	int	i;

	i = 0;
	while (line[i] && line[i] != '\n')
	{
		if (line[i] == 'P')
			map->player++;
		else if (line[i] == 'E')
			map->exit++;
		else if (line[i] == 'C')
			map->collectibles++;
		else if (line[i] == 'N')
			map->enemy++;
		else if (line[i] != '0' && line[i] != '1')
		{
			ft_printf("Invalid character '%c' at row %d, col %d\n",
				line[i], row, i);
			return (0);
		}
		i++;
	}
	return (i);
}

static int	validate_line(char *line, t_map *map, int row)
{
	int	len;

	len = validate_chars(line, row, map);
	if (len == 0)
		return (0);
	if (row == 0)
		map->cols = len;
	else if (len != map->cols)
		return (0);
	if (map->player > 1 || map->exit > 1)
		return (0);
	return (1);
}

int	parse_map(t_map *map, int fd)
{
	char	*line;
	int		i;

	i = 0;
	map->player = 0;
	map->exit = 0;
	map->collectibles = 0;
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		if (!validate_line(line, map, i))
			return (free(line), clean_grid(map->grid, i), 0);
		map->grid[i++] = line;
	}
	map->grid[i] = NULL;
	if (!validate_path(map))
		return (clean_grid(map->grid, i), -2);
	if (!validate_walls(map))
		return (clean_grid(map->grid, i), -1);
	return (1);
}
