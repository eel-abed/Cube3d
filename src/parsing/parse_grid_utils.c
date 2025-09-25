/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_grid_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eel-abed <eel-abed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 21:42:28 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/25 21:42:39 by eel-abed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	process_map_reading_loop(t_game *game, int fd, int *vars,
		int map_lines)
{
	char	*line;
	int		result;

	line = get_next_line(fd);
	while (line != NULL)
	{
		result = process_line_reading(game, line, vars, map_lines);
		if (result == 1)
			return (free(line), 1);
		if (result == 2)
		{
			free(line);
			break ;
		}
		free(line);
		line = get_next_line(fd);
	}
	return (0);
}

int	read_map_lines(t_game *game, int fd, int map_lines, int *max_width)
{
	int	vars[4];
	int	result;

	vars[0] = 0;
	vars[1] = 0;
	vars[2] = 0;
	vars[3] = 0;
	*max_width = 0;
	result = process_map_reading_loop(game, fd, vars, map_lines);
	if (result != 0)
		return (result);
	*max_width = vars[1];
	game->map.grid[vars[0]] = NULL;
	return (0);
}
