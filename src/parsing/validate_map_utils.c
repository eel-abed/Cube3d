/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mafourni <mafourni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 18:53:49 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/25 21:22:15 by mafourni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	validate_map(t_game *game)
{
	if (validate_chars(game) != 0)
		return (1);
	if (validate_walls(game) != 0)
		return (1);
	if (validate_no_isolated_walls(game) != 0)
		return (1);
	return (0);
}

int	validate_walls(t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (i < game->map.height)
	{
		j = 0;
		while (game->map.grid[i][j])
		{
			if (is_playable_char(game->map.grid[i][j]))
			{
				if (!is_surrounded_by_walls(game, i, j))
				{
					printf("Error\nMap is not surrounded by walls\n");
					return (1);
				}
			}
			j++;
		}
		i++;
	}
	return (0);
}

int	validate_chars(t_game *game)
{
	int	player_count;
	int	i;

	player_count = 0;
	i = 0;
	while (i < game->map.height)
	{
		if (validate_row_chars(game, i, &player_count))
			return (1);
		i++;
	}
	if (player_count != 1)
	{
		printf("Error\nMap must have exactly one player starting position\n");
		return (1);
	}
	return (0);
}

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

int	validate_no_isolated_walls(t_game *game)
{
	char	**visited;
	int		i;
	int		j;
	int		player_y = -1, player_x;
	int		adjacent_to_playable;

	visited = (char **)malloc(sizeof(char *) * game->map.height);
	if (!visited)
		return (1);
	i = 0;
	while (i < game->map.height)
	{
		visited[i] = (char *)ft_calloc(game->map.width + 1, sizeof(char));
		if (!visited[i])
		{
			while (--i >= 0)
				free(visited[i]);
			free(visited);
			return (1);
		}
		i++;
	}
	// Find the player position to start flood fill from walls adjacent to playable area
	player_y = -1, player_x = -1;
	i = 0;
	while (i < game->map.height && player_y == -1)
	{
		j = 0;
		while (j < (int)ft_strlen(game->map.grid[i]))
		{
			if (game->map.grid[i][j] == 'N' || game->map.grid[i][j] == 'S'
				|| game->map.grid[i][j] == 'E' || game->map.grid[i][j] == 'W')
			{
				player_y = i;
				player_x = j;
				break ;
			}
			j++;
		}
		i++;
	}
	// Start flood fill from walls adjacent to playable areas (starting from player area)
	i = 0;
	while (i < game->map.height)
	{
		j = 0;
		while (j < (int)ft_strlen(game->map.grid[i]))
		{
			if (game->map.grid[i][j] == '1')
			{
				// Check if this wall is adjacent to a playable space
				adjacent_to_playable = 0;
				if ((i > 0 && (game->map.grid[i - 1][j] == '0'
							|| game->map.grid[i - 1][j] == 'N'
							|| game->map.grid[i - 1][j] == 'S'
							|| game->map.grid[i - 1][j] == 'E'
							|| game->map.grid[i - 1][j] == 'W'))
					|| (i < game->map.height - 1
						&& j < (int)ft_strlen(game->map.grid[i + 1])
						&& (game->map.grid[i + 1][j] == '0' || game->map.grid[i
							+ 1][j] == 'N' || game->map.grid[i + 1][j] == 'S'
							|| game->map.grid[i + 1][j] == 'E'
							|| game->map.grid[i + 1][j] == 'W')) || (j > 0
						&& (game->map.grid[i][j - 1] == '0'
							|| game->map.grid[i][j - 1] == 'N'
							|| game->map.grid[i][j - 1] == 'S'
							|| game->map.grid[i][j - 1] == 'E'
							|| game->map.grid[i][j - 1] == 'W'))
					|| (j < (int)ft_strlen(game->map.grid[i]) - 1
						&& (game->map.grid[i][j + 1] == '0'
							|| game->map.grid[i][j + 1] == 'N'
							|| game->map.grid[i][j + 1] == 'S'
							|| game->map.grid[i][j + 1] == 'E'
							|| game->map.grid[i][j + 1] == 'W')))
				{
					adjacent_to_playable = 1;
				}
				if (adjacent_to_playable)
				{
					flood_fill_mark_connected(game, visited, i, j);
				}
			}
			j++;
		}
		i++;
	}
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
				while (i < game->map.height)
					free(visited[i++]);
				free(visited);
				return (1);
			}
			j++;
		}
		i++;
	}
	i = 0;
	while (i < game->map.height)
		free(visited[i++]);
	free(visited);
	return (0);
}
