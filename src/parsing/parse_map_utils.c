/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eel-abed <eel-abed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 18:28:40 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/25 22:18:32 by eel-abed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	parse_map(t_game *game, char *file_path)
{
	int	fd;

	fd = validate_file_and_open(file_path);
	if (fd == -1)
		return (1);
	if (process_map_data(game, fd, file_path) != 0)
	{
		close(fd);
		return (1);
	}
	close(fd);
	return (0);
}

int	parse_textures_and_colors(t_game *game, int fd)
{
	int	textures_found;

	textures_found = 0;
	initialize_map_data(game);
	if (read_texture_lines(game, fd, &textures_found))
		return (1);
	if (textures_found < 6)
	{
		printf("Error\nMissing texture or color information\n");
		return (1);
	}
	return (0);
}

int	validate_file_and_open(char *file_path)
{
	if (!check_file_extension(file_path))
	{
		printf("Error\nInvalid file extension: %s\n", file_path);
		return (-1);
	}
	return (open_map_file(file_path));
}

int	process_map_data(t_game *game, int fd, char *file_path)
{
	if (parse_textures_and_colors(game, fd) != 0)
		return (1);
	if (parse_map_grid(game, fd, file_path) != 0)
		return (1);
	if (validate_map(game) != 0)
		return (1);
	return (0);
}

int	extract_texture_identifier(char *trimmed_line, char **identifier,
	char **path_start)
{
	if (ft_strncmp(trimmed_line, "NO", 2) == 0 || ft_strncmp(trimmed_line, "SO",
			2) == 0 || ft_strncmp(trimmed_line, "EA", 2) == 0
		|| ft_strncmp(trimmed_line, "WE", 2) == 0)
	{
		*identifier = malloc(3);
		if (!*identifier)
			return (1);
		ft_memcpy(*identifier, trimmed_line, 2);
		(*identifier)[2] = '\0';
		*path_start = trimmed_line + 2;
		return (0);
	}
	return (1);
}
