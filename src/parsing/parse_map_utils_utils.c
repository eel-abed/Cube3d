/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_utils_utils.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eel-abed <eel-abed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 21:50:02 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/25 21:50:19 by eel-abed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	process_no_texture(t_game *game, char *trimmed_line, int *textures_found)
{
	if (parse_texture(&game->map.no_texture, trimmed_line) == 0)
	{
		(*textures_found)++;
		return (0);
	}
	return (1);
}

int	process_so_texture(t_game *game, char *trimmed_line, int *textures_found)
{
	if (parse_texture(&game->map.so_texture, trimmed_line) == 0)
	{
		(*textures_found)++;
		return (0);
	}
	return (1);
}

int	process_we_texture(t_game *game, char *trimmed_line, int *textures_found)
{
	if (parse_texture(&game->map.we_texture, trimmed_line) == 0)
	{
		(*textures_found)++;
		return (0);
	}
	return (1);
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
		result = process_no_texture(game, trimmed_line, textures_found);
	else if (ft_strncmp(trimmed_line, "SO ", 3) == 0)
		result = process_so_texture(game, trimmed_line, textures_found);
	else if (ft_strncmp(trimmed_line, "WE ", 3) == 0)
		result = process_we_texture(game, trimmed_line, textures_found);
	free(trimmed_line);
	return (result);
}
