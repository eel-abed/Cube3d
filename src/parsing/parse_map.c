/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eel-abed <eel-abed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 19:12:59 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/25 19:13:13 by eel-abed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	initialize_map_data(t_game *game)
{
	game->map.no_texture = NULL;
	game->map.so_texture = NULL;
	game->map.we_texture = NULL;
	game->map.ea_texture = NULL;
	game->map.floor_color = -1;
	game->map.ceiling_color = -1;
}

int	process_texture_line(t_game *game, char *line, int *textures_found)
{
	char	*trimmed_line;
	int		result;

	trimmed_line = trim_whitespace(line);
	if (!trimmed_line)
		return (1);
	result = 0;
	if (ft_strncmp(trimmed_line, "NO ", 3) == 0)
	{
		if (parse_texture(&game->map.no_texture, trimmed_line) == 0)
			(*textures_found)++;
		else
			result = 1;
	}
	else if (ft_strncmp(trimmed_line, "SO ", 3) == 0)
	{
		if (parse_texture(&game->map.so_texture, trimmed_line) == 0)
			(*textures_found)++;
		else
			result = 1;
	}
	else if (ft_strncmp(trimmed_line, "WE ", 3) == 0)
	{
		if (parse_texture(&game->map.we_texture, trimmed_line) == 0)
			(*textures_found)++;
		else
			result = 1;
	}
	free(trimmed_line);
	return (result);
}

int	process_remaining_elements(t_game *game, char *line, int *textures_found)
{
	char	*trimmed_line;
	int		result;

	trimmed_line = trim_whitespace(line);
	if (!trimmed_line)
		return (1);
	result = 0;
	if (ft_strncmp(trimmed_line, "EA ", 3) == 0)
	{
		if (parse_texture(&game->map.ea_texture, trimmed_line) == 0)
			(*textures_found)++;
		else
			result = 1;
	}
	else if (ft_strncmp(trimmed_line, "F ", 2) == 0)
	{
		if (parse_color(trimmed_line, &game->map.floor_color) == 0)
			(*textures_found)++;
		else
			result = 1;
	}
	else if (ft_strncmp(trimmed_line, "C ", 2) == 0)
	{
		if (parse_color(trimmed_line, &game->map.ceiling_color) == 0)
			(*textures_found)++;
		else
			result = 1;
	}
	free(trimmed_line);
	return (result);
}

int	process_line_content(t_game *game, char *line, int *textures_found)
{
	if (process_texture_line(game, line, textures_found)
		|| process_remaining_elements(game, line, textures_found))
		return (1);
	return (0);
}

int	read_texture_lines(t_game *game, int fd, int *textures_found)
{
	char	*line;

	line = get_next_line(fd);
	while (*textures_found < 6 && line != NULL)
	{
		if (is_empty_line(line))
		{
			free(line);
			line = get_next_line(fd);
			continue ;
		}
		if (process_line_content(game, line, textures_found))
		{
			free(line);
			return (1);
		}
		free(line);
		line = get_next_line(fd);
	}
	if (line)
		free(line);
	return (0);
}
