/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_WESH.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eel-abed <eel-abed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 22:18:20 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/25 22:18:37 by eel-abed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	process_texture_assignment(char **dest, char *identifier,
	char *texture_path)
{
	if (*dest)
	{
		printf("Error\nTexture %s already defined\n", identifier);
		return (1);
	}
	else if (validate_texture_file(texture_path) != 0)
	{
		return (1);
	}
	else
	{
		*dest = ft_strdup(texture_path);
		return (*dest == NULL);
	}
}

int	parse_texture(char **dest, char *line)
{
	char	*trimmed_line;
	char	*identifier;
	char	*path_start;
	char	*texture_path;
	int		result;

	trimmed_line = trim_whitespace(line);
	if (!trimmed_line)
		return (1);
	if (extract_texture_identifier(trimmed_line, &identifier, &path_start))
		return (free(trimmed_line), 1);
	texture_path = trim_whitespace(path_start);
	if (!texture_path)
		return (free(identifier), free(trimmed_line), 1);
	result = process_texture_assignment(dest, identifier, texture_path);
	free(identifier);
	free(texture_path);
	free(trimmed_line);
	return (result);
}
