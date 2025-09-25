/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_abu.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eel-abed <eel-abed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 21:52:03 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/25 21:52:07 by eel-abed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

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
