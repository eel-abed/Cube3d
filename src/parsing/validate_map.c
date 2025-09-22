/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eel-abed <eel-abed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 19:13:52 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/22 19:12:04 by eel-abed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static void	set_player_position(t_game *game, int i, int j)
{
	game->player.x = j + 0.5;
	game->player.y = i + 0.5;
	game->player.orientation = game->map.grid[i][j];
}

int	validate_row_chars(t_game *game, int i, int *player_count)
{
	int	j;

	j = 0;
	while (game->map.grid[i][j])
	{
		if (!is_valid_char(game->map.grid[i][j]))
		{
			printf("Error\nInvalid character in map: %c\n",
				game->map.grid[i][j]);
			return (1);
		}
		if (is_player_char(game->map.grid[i][j]))
		{
			(*player_count)++;
			set_player_position(game, i, j);
		}
		j++;
	}
	return (0);
}

int	check_boundaries(t_game *game, int y, int x)
{
	if (y == 0 || y == game->map.height - 1 || x == 0
		|| x >= (int)ft_strlen(game->map.grid[y]) - 1)
		return (0);
	return (1);
}

int	check_adjacent_spaces(t_game *game, int y, int x)
{
	if (y > 0 && (x >= (int)ft_strlen(game->map.grid[y - 1]) || game->map.grid[y
				- 1][x] == ' '))
		return (0);
	if (y < game->map.height - 1 && (x >= (int)ft_strlen(game->map.grid[y + 1])
			|| game->map.grid[y + 1][x] == ' '))
		return (0);
	if (game->map.grid[y][x - 1] == ' ')
		return (0);
	if (game->map.grid[y][x + 1] == ' ' || game->map.grid[y][x + 1] == '\0')
		return (0);
	return (1);
}

int	is_playable_char(char c)
{
	return (c == '0' || c == 'N' || c == 'S' || c == 'E' || c == 'W');
}
