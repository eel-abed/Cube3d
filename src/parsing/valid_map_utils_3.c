/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   valid_map3utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mafourni <mafourni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 21:37:08 by mafourni          #+#    #+#             */
/*   Updated: 2025/09/25 21:41:29 by mafourni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	is_valid_char(char c)
{
	return (c == '0' || c == '1' || c == 'B' || c == 'N' || c == 'S' || c == 'E'
		|| c == 'W');
}

int	is_surrounded_by_walls(t_game *game, int y, int x)
{
	if (game->map.grid[y][x] == '1' || game->map.grid[y][x] == 'B')
		return (1);
	if (!check_boundaries(game, y, x))
		return (0);
	return (check_adjacent_spaces(game, y, x));
}

void	flood_fill_mark_connected(t_game *game, char **visited, int y, int x)
{
	if (y < 0 || y >= game->map.height || x < 0)
		return ;
	if (x >= (int)ft_strlen(game->map.grid[y]))
		return ;
	if (visited[y][x] == '1')
		return ;
	if (game->map.grid[y][x] != '1')
		return ;
	visited[y][x] = '1';
	flood_fill_mark_connected(game, visited, y - 1, x);
	flood_fill_mark_connected(game, visited, y + 1, x);
	flood_fill_mark_connected(game, visited, y, x - 1);
	flood_fill_mark_connected(game, visited, y, x + 1);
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
