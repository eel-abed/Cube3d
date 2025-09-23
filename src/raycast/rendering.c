/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eel-abed <eel-abed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 13:16:32 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/22 19:33:33 by eel-abed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	draw_textured_line(t_game *game, t_ray *ray, int x)
{
	int	y;
	int	color;

	y = 0;
	while (y < ray->draw_start)
	{
		pixel_put_img(game, x, y, game->map.ceiling_color);
		y++;
	}
	y = ray->draw_start;
	while (y <= ray->draw_end)
	{
		color = get_texture_color(game, ray, y);
		pixel_put_img(game, x, y, color);
		y++;
	}
	y = ray->draw_end + 1;
	while (y < WINDOW_HEIGHT)
	{
		pixel_put_img(game, x, y, game->map.floor_color);
		y++;
	}
}

void	cast_rays(t_game *game)
{
	t_ray	ray;
	int		x;

	x = 0;
	while (x < WINDOW_WIDTH)
	{
		cast_single_ray(game, &ray, x);
		draw_textured_line(game, &ray, x);
		x++;
	}
}

int	render_frame(t_game *game)
{
	process_continuous_input(game);
	cast_rays(game);
	mlx_put_image_to_window(game->mlx, game->win, game->img, 0, 0);
	return (0);
}

void	cast_single_ray(t_game *game, t_ray *ray, int x)
{
	calculate_ray_direction(game, ray, x);
	calculate_step_and_side_dist(game, ray);
	perform_dda(game, ray);
	calculate_wall_distance(game, ray);
	calculate_line_height(ray);
}
