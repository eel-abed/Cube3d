/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eel-abed <eel-abed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 18:19:16 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/23 18:19:54 by eel-abed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

int	handle_keypress(int keycode, t_game *game)
{
	if (keycode == KEY_ESC)
		game->keys.esc = 1;
	else if (keycode == KEY_W)
		game->keys.w = 1;
	else if (keycode == KEY_S)
		game->keys.s = 1;
	else if (keycode == KEY_A)
		game->keys.a = 1;
	else if (keycode == KEY_D)
		game->keys.d = 1;
	else if (keycode == KEY_LEFT)
		game->keys.left = 1;
	else if (keycode == KEY_RIGHT)
		game->keys.right = 1;
	return (0);
}

int	handle_keyrelease(int keycode, t_game *game)
{
	if (keycode == KEY_ESC)
		game->keys.esc = 0;
	else if (keycode == KEY_W)
		game->keys.w = 0;
	else if (keycode == KEY_S)
		game->keys.s = 0;
	else if (keycode == KEY_A)
		game->keys.a = 0;
	else if (keycode == KEY_D)
		game->keys.d = 0;
	else if (keycode == KEY_LEFT)
		game->keys.left = 0;
	else if (keycode == KEY_RIGHT)
		game->keys.right = 0;
	return (0);
}

void	process_continuous_input(t_game *game)
{
	if (game->keys.esc)
		handle_close(game);
	if (game->keys.w)
		move_player(game, game->player.dir_x * MOVE_SPEED, game->player.dir_y
			* MOVE_SPEED);
	if (game->keys.s)
		move_player(game, -game->player.dir_x * MOVE_SPEED, -game->player.dir_y
			* MOVE_SPEED);
	if (game->keys.a)
		move_player(game, game->player.dir_y * MOVE_SPEED, -game->player.dir_x
			* MOVE_SPEED);
	if (game->keys.d)
		move_player(game, -game->player.dir_y * MOVE_SPEED, game->player.dir_x
			* MOVE_SPEED);
	if (game->keys.left)
		rotate_player(game, -ROTATE_SPEED);
	if (game->keys.right)
		rotate_player(game, ROTATE_SPEED);
}

int	handle_close(t_game *game)
{
	clean_exit(game, 0);
	return (0);
}

void	init_game(t_game *game)
{
	ft_bzero(game, sizeof(t_game));
	ft_bzero(&game->keys, sizeof(t_keys));
}
