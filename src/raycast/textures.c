/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eel-abed <eel-abed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 13:16:47 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/23 18:05:07 by eel-abed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static int	load_single_texture(t_game *game, t_texture *texture, char *path)
{
	texture->img = mlx_xpm_file_to_image(game->mlx, path, &texture->width,
			&texture->height);
	if (!texture->img)
	{
		printf("Error: Failed to load texture %s\n", path);
		return (0);
	}
	texture->data = mlx_get_data_addr(texture->img, &texture->bpp,
			&texture->size_line, &texture->endian);
	if (!texture->data)
	{
		printf("Error: Failed to get texture data address for %s\n", path);
		return (0);
	}
	return (1);
}

int	load_textures(t_game *game)
{
	if (!load_single_texture(game, &game->textures[0], game->map.no_texture))
		return (0);
	if (!load_single_texture(game, &game->textures[1], game->map.so_texture))
		return (0);
	if (!load_single_texture(game, &game->textures[2], game->map.we_texture))
		return (0);
	if (!load_single_texture(game, &game->textures[3], game->map.ea_texture))
		return (0);
	return (1);
}

int	get_texture_num(t_ray *ray)
{
	if (ray->side == 0)
	{
		if (ray->ray_dir_x > 0)
			return (3);
		else
			return (2);
	}
	else
	{
		if (ray->ray_dir_y > 0)
			return (1);
		else
			return (0);
	}
}

int	get_tex_x(t_game *game, t_ray *ray, t_texture *texture)
{
	double	wall_x;
	int		tex_x;

	if (ray->side == 0)
		wall_x = game->player.y + ray->perp_wall_dist * ray->ray_dir_y;
	else
		wall_x = game->player.x + ray->perp_wall_dist * ray->ray_dir_x;
	wall_x -= floor(wall_x);
	tex_x = (int)(wall_x * (double)texture->width);
	if (ray->side == 0 && ray->ray_dir_x > 0)
		tex_x = texture->width - tex_x - 1;
	if (ray->side == 1 && ray->ray_dir_y < 0)
		tex_x = texture->width - tex_x - 1;
	return (tex_x);
}

int	get_texture_color(t_game *game, t_ray *ray, int y)
{
	t_texture	*texture;
	int			tex_num;
	int			tex_x;
	int			tex_y;
	char		*pixel;
	double		step;
	double		tex_pos;

	tex_num = get_texture_num(ray);
	texture = &game->textures[tex_num];
	tex_x = get_tex_x(game, ray, texture);
	step = 1.0 * texture->height / ray->line_height;
	tex_pos = (y - WINDOW_HEIGHT / 2 + ray->line_height / 2) * step;
	tex_y = (int)tex_pos;
	if (tex_y < 0)
		tex_y = 0;
	if (tex_y >= texture->height)
		tex_y = texture->height - 1;
	pixel = texture->data + (tex_y * texture->size_line + tex_x * (texture->bpp
				/ 8));
	return (*(unsigned int *)pixel);
}
