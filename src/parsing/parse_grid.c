/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_grid.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mafourni <mafourni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 19:13:42 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/25 21:26:40 by mafourni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	is_map_line(char *line)
{
	int	i;

	i = 0;
	while (line[i] && (line[i] == ' ' || line[i] == '\t'))
		i++;
	if (line[i] == '1' || line[i] == '0')
		return (1);
	return (0);
}

int	count_map_lines(int fd)
{
	char	*line;
	int		map_lines;

	map_lines = 0;
	line = get_next_line(fd);
	while (line != NULL)
	{
		if (is_map_line(line))
			map_lines++;
		free(line);
		line = get_next_line(fd);
	}
	return (map_lines);
}

int	allocate_map_memory(t_game *game, int map_lines)
{
	if (map_lines == 0)
	{
		printf("Error\nEmpty map\n");
		return (1);
	}
	game->map.grid = (char **)malloc(sizeof(char *) * (map_lines + 1));
	if (!game->map.grid)
		return (1);
	game->map.height = map_lines;
	return (0);
}

void	process_map_line(t_game *game, char *line, int *i, int *max_width)
{
	int	len;

	len = ft_strlen(line);
	if (len > 0 && line[len - 1] == '\n')
		line[len - 1] = '\0';
	game->map.grid[*i] = ft_strdup(line);
	convert_spaces_to_zeros(game->map.grid[*i]);
	len = ft_strlen(game->map.grid[*i]);
	if (len > *max_width)
		*max_width = len;
	(*i)++;
}

int	read_map_lines(t_game *game, int fd, int map_lines, int *max_width)
{
	char	*line;
	int		i;
	int		map_started;
	int		map_ended;

	i = 0;
	*max_width = 0;
	map_started = 0;
	map_ended = 0;
	line = get_next_line(fd);
	while (line != NULL)
	{
		if (is_map_line(line))
		{
			if (map_ended)
				return(printf("Error\nMap has gaps - found map content after empty lines\n"),free(line),1);
			map_started = 1;
			process_map_line(game, line, &i, max_width);
			if (i >= map_lines)
			{
				free(line);
				break ;
			}
		}
		else if (map_started && (line[0] == '\n' || line[0] == '\0'))
			map_ended = 1;
		free(line);
		line = get_next_line(fd);
	}
	game->map.grid[i] = NULL;
	return (0);
}
