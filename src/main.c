/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eel-abed <eel-abed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 20:10:00 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/23 18:19:52 by eel-abed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

static void	clean_textures(t_game *game)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		if (game->textures[i].img)
			mlx_destroy_image(game->mlx, game->textures[i].img);
		i++;
	}
}

static void	clean_mlx(t_game *game)
{
	if (game->img)
		mlx_destroy_image(game->mlx, game->img);
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
}

static void	clean_map_data(t_game *game)
{
	int	i;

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
}

void	clean_exit(t_game *game, int status)
{
	clean_textures(game);
	clean_mlx(game);
	clean_map_data(game);
	exit(status);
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
		mlx_hook(game.win, 2, 1L << 0, handle_keypress, &game);
		mlx_hook(game.win, 3, 1L << 1, handle_keyrelease, &game);
		mlx_hook(game.win, 17, 1L << 17, handle_close, &game);
		mlx_loop_hook(game.mlx, render_frame, &game);
		render_frame(&game);
		mlx_loop(game.mlx);
	}
	else
		return (1);
	clean_exit(&game, 0);
	return (0);
}
