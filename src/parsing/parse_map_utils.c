/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eel-abed <eel-abed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 18:28:40 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/22 18:48:06 by eel-abed         ###   ########.fr       */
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

int	parse_texture(char **dest, char *line)
{
	char	**split;

	split = ft_split(line, ' ');
	if (!split)
		return (1);
	if (validate_split_format(split, line))
	{
		ft_free_tab(split);
		return (1);
	}
	if (validate_and_process_texture(split, dest))
	{
		ft_free_tab(split);
		return (1);
	}
	ft_free_tab(split);
	return (0);
}
