/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_graphics.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mafourni <mafourni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 13:16:55 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/22 14:43:59 by mafourni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	init_graphics(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		return (printf("Error, Failed to initialize mlx\n"), 0);
	game->win = mlx_new_window(game->mlx, WINDOW_WIDTH, WINDOW_HEIGHT, "Cub3D");
	if (!game->win)
		return (printf("Error, Failed to create window\n"), 0);
	game->img = mlx_new_image(game->mlx, WINDOW_WIDTH, WINDOW_HEIGHT);
	if (!game->img)
		return (printf("Error, Failed to create image\n"), 0);
	game->img_data = mlx_get_data_addr(game->img, &game->bpp, &game->size_line,
			&game->endian);
	if (!game->img_data)
		return (printf("Error, Failed to get image data adress\n"), 0);
	return (1);
}

void	init_player_dir_vector(t_game *game)
{
	if (game->player.orientation == 'N')
	{
		game->player.dir_x = 0;
		game->player.dir_y = -1;
	}
	else if (game->player.orientation == 'S')
	{
		game->player.dir_x = 0;
		game->player.dir_y = 1;
	}
	else if (game->player.orientation == 'E')
	{
		game->player.dir_x = 1;
		game->player.dir_y = 0;
	}
	else if (game->player.orientation == 'W')
	{
		game->player.dir_x = -1;
		game->player.dir_y = 0;
	}
}

void	init_camera_plane(t_game *game)
{
	if (game->player.orientation == 'N')
	{
		game->player.plane_x = 0.66;
		game->player.plane_y = 0;
	}
	else if (game->player.orientation == 'S')
	{
		game->player.plane_x = -0.66;
		game->player.plane_y = 0;
	}
	else if (game->player.orientation == 'E')
	{
		game->player.plane_x = 0;
		game->player.plane_y = 0.66;
	}
	else if (game->player.orientation == 'W')
	{
		game->player.plane_x = 0;
		game->player.plane_y = -0.66;
	}
}

void	init_player_direction(t_game *game)
{
	init_player_dir_vector(game);
	init_camera_plane(game);
}

void	pixel_put_img(t_game *game, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || x >= WINDOW_WIDTH || y < 0 || y >= WINDOW_HEIGHT)
		return ;
	dst = game->img_data + (y * game->size_line + x * (game->bpp / 8));
	*(unsigned int *)dst = color;
}
