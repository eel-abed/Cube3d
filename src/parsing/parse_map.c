/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eel-abed <eel-abed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 19:12:59 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/25 21:51:56 by eel-abed         ###   ########.fr       */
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

int	process_ea_texture(t_game *game, char *trimmed_line, int *textures_found)
{
	if (parse_texture(&game->map.ea_texture, trimmed_line) == 0)
	{
		(*textures_found)++;
		return (0);
	}
	return (1);
}

int	process_floor_color(t_game *game, char *trimmed_line, int *textures_found)
{
	if (parse_color(trimmed_line, &game->map.floor_color) == 0)
	{
		(*textures_found)++;
		return (0);
	}
	return (1);
}

int	process_ceiling_color(t_game *game, char *trimmed_line, int *textures_found)
{
	if (parse_color(trimmed_line, &game->map.ceiling_color) == 0)
	{
		(*textures_found)++;
		return (0);
	}
	return (1);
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
		result = process_ea_texture(game, trimmed_line, textures_found);
	else if (ft_strncmp(trimmed_line, "F ", 2) == 0)
		result = process_floor_color(game, trimmed_line, textures_found);
	else if (ft_strncmp(trimmed_line, "C ", 2) == 0)
		result = process_ceiling_color(game, trimmed_line, textures_found);
	free(trimmed_line);
	return (result);
}
