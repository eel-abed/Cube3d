/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eel-abed <eel-abed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 18:53:49 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/22 19:02:15 by eel-abed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	validate_map(t_game *game)
{
	if (validate_chars(game) != 0)
		return (1);
	if (validate_walls(game) != 0)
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
	return (c == '0' || c == '1' || c == 'N' || c == 'S' || c == 'E' || c == 'W'
		|| c == ' ');
}

int	is_surrounded_by_walls(t_game *game, int y, int x)
{
	if (game->map.grid[y][x] == ' ' || game->map.grid[y][x] == '1')
		return (1);
	if (!check_boundaries(game, y, x))
		return (0);
	return (check_adjacent_spaces(game, y, x));
}
