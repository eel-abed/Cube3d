/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_and_hooks.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mafourni <mafourni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 16:15:59 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/26 15:32:09 by mafourni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

int	initialize_game(t_game *game)
{
	if (!init_graphics(game))
		return (0);
	init_player_direction(game);
	if (!load_textures(game))
		return (0);
	return (1);
}

void	setup_hooks_and_run(t_game *game)
{
	mlx_hook(game->win, 2, 1L << 0, handle_keypress, game);
	mlx_hook(game->win, 3, 1L << 1, handle_keyrelease, game);
	mlx_hook(game->win, 17, 1L << 17, handle_close, game);
	mlx_loop_hook(game->mlx, render_frame, game);
	render_frame(game);
	mlx_loop(game->mlx);
}

void	init_game(t_game *game)
{
	ft_bzero(game, sizeof(t_game));
	ft_bzero(&game->keys, sizeof(t_keys));
}
