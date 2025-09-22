/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_textures.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eel-abed <eel-abed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 19:12:56 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/22 18:52:15 by eel-abed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	validate_texture_file(char *path)
{
	int	fd;
	int	len;

	len = ft_strlen(path);
	if (len < 4 || ft_strncmp(path + len - 4, ".xpm", 4) != 0)
	{
		printf("Error\nTexture file must have .xpm extension: %s\n", path);
		return (1);
	}
	fd = open(path, O_RDONLY);
	if (fd == -1)
	{
		printf("Error\nCannot open texture file: %s\n", path);
		return (1);
	}
	close(fd);
	return (0);
}

int	validate_split_format(char **split, char *line)
{
	int	len;

	len = 0;
	while (split[len])
		len++;
	if (len != 2)
	{
		printf("Error\nInvalid texture format: %s", line);
		return (1);
	}
	return (0);
}

static int	check_texture_already_defined(char **dest, char **split)
{
	if (*dest)
	{
		printf("Error\nTexture %s already defined\n", split[0]);
		return (1);
	}
	return (0);
}

static void	clean_texture_path(char *path)
{
	int	len;

	len = ft_strlen(path);
	if (len > 0 && path[len - 1] == '\n')
		path[len - 1] = '\0';
}

int	validate_and_process_texture(char **split, char **dest)
{
	if (check_texture_already_defined(dest, split))
		return (1);
	clean_texture_path(split[1]);
	if (validate_texture_file(split[1]) != 0)
		return (1);
	*dest = ft_strdup(split[1]);
	if (!*dest)
		return (1);
	return (0);
}
