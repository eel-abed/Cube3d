/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eel-abed <eel-abed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 20:10:00 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/22 19:33:33 by eel-abed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

void	init_game(t_game *game)
{
	ft_bzero(game, sizeof(t_game));
	ft_bzero(&game->keys, sizeof(t_keys));
}

void	clean_exit(t_game *game, int status)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		if (game->textures[i].img)
			mlx_destroy_image(game->mlx, game->textures[i].img);
		i++;
	}
	if (game->img)
		mlx_destroy_image(game->mlx, game->img);
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}

	if (game->map.grid)
	{
		i = 0;
		while (i < game->map.height)
		{
			free(game->map.grid[i]);
			i++;
		}
		free(game->map.grid);
	}
	if (game->map.no_texture)
		free(game->map.no_texture);
	if (game->map.so_texture)
		free(game->map.so_texture);
	if (game->map.we_texture)
		free(game->map.we_texture);
	if (game->map.ea_texture)
		free(game->map.ea_texture);
	exit(status);
}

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
		move_player(game, game->player.dir_x * MOVE_SPEED, game->player.dir_y * MOVE_SPEED);
	if (game->keys.s)
		move_player(game, -game->player.dir_x * MOVE_SPEED, -game->player.dir_y * MOVE_SPEED);
	if (game->keys.a)
		move_player(game, game->player.dir_y * MOVE_SPEED, -game->player.dir_x * MOVE_SPEED);
	if (game->keys.d)
		move_player(game, -game->player.dir_y * MOVE_SPEED, game->player.dir_x * MOVE_SPEED);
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

int	main(int argc, char **argv)
{
	t_game	game;

	if (argc != 2)
		return (write(2, "Error\nUsage: ./cub3D <map.cub>\n", 31), 1);
	init_game(&game);
	if (parse_map(&game, argv[1]) == 0)
	{
		if (!init_graphics(&game))
			clean_exit(&game, 1);
		init_player_direction(&game);
		if (!load_textures(&game))
			clean_exit(&game, 1);

		mlx_hook(game.win, 2, 1L<<0, handle_keypress, &game);
		mlx_hook(game.win, 3, 1L<<1, handle_keyrelease, &game);
		mlx_hook(game.win, 17, 1L<<17, handle_close, &game);
		mlx_loop_hook(game.mlx, render_frame, &game);

		render_frame(&game);

		mlx_loop(game.mlx);
	}
	else
		return (1);
	clean_exit(&game, 0);
	return (0);
}
