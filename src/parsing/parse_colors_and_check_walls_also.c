/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   new.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mafourni <mafourni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 21:58:41 by mafourni          #+#    #+#             */
/*   Updated: 2025/09/25 22:01:10 by mafourni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	free_visited_array(char **visited, int height)
{
	int	i;

	i = 0;
	while (i < height)
		free(visited[i++]);
	free(visited);
}

char	**allocate_visited_array(t_game *game)
{
	char	**visited;
	int		i;

	visited = (char **)malloc(sizeof(char *) * game->map.height);
	if (!visited)
		return (NULL);
	i = 0;
	while (i < game->map.height)
	{
		visited[i] = (char *)ft_calloc(game->map.width + 1, sizeof(char));
		if (!visited[i])
		{
			while (--i >= 0)
				free(visited[i]);
			free(visited);
			return (NULL);
		}
		i++;
	}
	return (visited);
}

int	is_wall_adjacent_to_playable(t_game *game, int i, int j)
{
	if ((i > 0 && (game->map.grid[i - 1][j] == '0' || game->map.grid[i
				- 1][j] == 'N' || game->map.grid[i - 1][j] == 'S'
				|| game->map.grid[i - 1][j] == 'E' || game->map.grid[i
				- 1][j] == 'W')) || (i < game->map.height - 1
			&& j < (int)ft_strlen(game->map.grid[i + 1]) && (game->map.grid[i
				+ 1][j] == '0' || game->map.grid[i + 1][j] == 'N'
				|| game->map.grid[i + 1][j] == 'S' || game->map.grid[i
				+ 1][j] == 'E' || game->map.grid[i + 1][j] == 'W')) || (j > 0
			&& (game->map.grid[i][j - 1] == '0' || game->map.grid[i][j
				- 1] == 'N' || game->map.grid[i][j - 1] == 'S'
				|| game->map.grid[i][j - 1] == 'E' || game->map.grid[i][j
				- 1] == 'W')) || (j < (int)ft_strlen(game->map.grid[i]) - 1
			&& (game->map.grid[i][j + 1] == '0' || game->map.grid[i][j
				+ 1] == 'N' || game->map.grid[i][j + 1] == 'S'
				|| game->map.grid[i][j + 1] == 'E' || game->map.grid[i][j
				+ 1] == 'W')))
		return (1);
	return (0);
}

int	parse_color(char *line, int *color_dest)
{
	char	*trimmed_line;
	char	*identifier;
	char	*rgb_part;
	char	*cleaned_rgb;
	int		result;

	trimmed_line = trim_whitespace(line);
	if (!trimmed_line)
		return (1);
	rgb_part = extract_rgb_part(trimmed_line, &identifier);
	if (!rgb_part)
	{
		free(trimmed_line);
		return (1);
	}
	cleaned_rgb = clean_rgb_string(rgb_part);
	if (!cleaned_rgb)
		return (free(identifier), free(trimmed_line), 1);
	result = process_rgb_conversion(cleaned_rgb, color_dest);
	free(identifier);
	free(cleaned_rgb);
	free(trimmed_line);
	return (result);
}

int	parse_map_grid(t_game *game, int fd, char *file_path)
{
	int	map_lines;
	int	max_width;

	map_lines = count_map_lines(fd);
	if (allocate_map_memory(game, map_lines))
		return (1);
	close(fd);
	fd = open_map_file(file_path);
	if (read_map_lines(game, fd, map_lines, &max_width))
	{
		close(fd);
		return (1);
	}
	game->map.width = max_width;
	close(fd);
	return (0);
}
