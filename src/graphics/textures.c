/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eel-abed <eel-abed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 13:16:47 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/22 13:29:45 by eel-abed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../../include/cub3d.h"

static int	load_single_texture(t_game *game, t_texture *texture, char *path)
{
	texture->img = mlx_xpm_file_to_image(game->mlx, path,
			&texture->width, &texture->height);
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

int	get_texture_color(t_game *game, t_ray *ray, int y)
{
	t_texture	*texture;
	int			tex_num;
	int			tex_x;
	int			tex_y;
	char		*pixel;

	if (ray->side == 0)
	{
		if (ray->ray_dir_x > 0)
			tex_num = 3;
		else
			tex_num = 2;
	}
	else
	{
		if (ray->ray_dir_y > 0)
			tex_num = 1;
		else
			tex_num = 0;
	}
	
	texture = &game->textures[tex_num];
	
	
	double wall_x;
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
	
	
	tex_y = (y - ray->draw_start) * texture->height / ray->line_height;
	

	pixel = texture->data + (tex_y * texture->size_line + tex_x * (texture->bpp / 8));
	return (*(unsigned int *)pixel);
}
