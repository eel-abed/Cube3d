/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map_utils_utils.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mafourni <mafourni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 19:00:44 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/25 21:58:26 by mafourni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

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

int	validate_no_isolated_walls(t_game *game)
{
	char	**visited;
	int		result;

	visited = allocate_visited_array(game);
	if (!visited)
		return (1);
	mark_connected_walls(game, visited);
	result = check_isolated_walls(game, visited);
	free_visited_array(visited, game->map.height);
	return (result);
}

int	is_player_char(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

void	mark_connected_walls(t_game *game, char **visited)
{
	int	i;
	int	j;

	i = 0;
	while (i < game->map.height)
	{
		j = 0;
		while (j < (int)ft_strlen(game->map.grid[i]))
		{
			if (game->map.grid[i][j] == '1'
				&& is_wall_adjacent_to_playable(game, i, j))
				flood_fill_mark_connected(game, visited, i, j);
			j++;
		}
		i++;
	}
}

int	check_isolated_walls(t_game *game, char **visited)
{
	int	i;
	int	j;

	i = 0;
	while (i < game->map.height)
	{
		j = 0;
		while (j < (int)ft_strlen(game->map.grid[i]))
		{
			if (game->map.grid[i][j] == '1' && visited[i][j] != '1')
			{
				printf("Error\nIsolated wall detected at position (%d, %d)\n",
					i, j);
				return (1);
			}
			j++;
		}
		i++;
	}
	return (0);
}
