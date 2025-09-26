/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_colors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eel-abed <eel-abed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 19:13:27 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/22 18:40:38 by eel-abed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	validate_rgb_format(char *rgb_str)
{
	int	comma_count;
	int	i;

	comma_count = 0;
	i = 0;
	while (rgb_str[i])
	{
		if (rgb_str[i] == ',')
			comma_count++;
		i++;
	}
	if (comma_count != 2)
	{
		printf("Error\nInvalid RGB format - expected exactly 2 commas\n");
		return (1);
	}
	return (0);
}

int	validate_rgb_values(char **rgb)
{
	int	i;

	if (!rgb || !rgb[0] || !rgb[1] || !rgb[2])
	{
		printf("Error\nInvalid RGB format - missing values\n");
		return (1);
	}
	i = 0;
	while (rgb[i])
		i++;
	if (i != 3)
	{
		printf("Error\nInvalid RGB format - expected exactly 3 values\n");
		return (1);
	}
	if (rgb[0][0] == '\0' || rgb[1][0] == '\0' || rgb[2][0] == '\0'
		|| rgb[2][0] == '\n' || (rgb[2][0] == '\n' && rgb[2][1] == '\0'))
	{
		printf("Error\nEmpty or invalid RGB value\n");
		return (1);
	}
	return (0);
}

int	convert_and_validate_rgb(char **rgb, int *color_dest)
{
	int	r;
	int	g;
	int	b;

	r = ft_atoi(rgb[0]);
	g = ft_atoi(rgb[1]);
	b = ft_atoi(rgb[2]);
	if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
	{
		printf("Error\nRGB values must be between 0 and 255\n");
		return (1);
	}
	*color_dest = (r << 16) | (g << 8) | b;
	return (0);
}

int	parse_split_validation(char **split)
{
	int	i;

	if (!split || !split[1])
		return (1);
	i = 0;
	while (split[i])
		i++;
	if (i != 2)
	{
		printf("Error\nInvalid color format\n");
		return (1);
	}
	return (0);
}

int	process_rgb_conversion(char *rgb_str, int *color_dest)
{
	char	**rgb;

	if (validate_rgb_format(rgb_str))
		return (1);
	rgb = ft_split(rgb_str, ',');
	if (validate_rgb_values(rgb) || convert_and_validate_rgb(rgb, color_dest))
	{
		ft_free_tab(rgb);
		return (1);
	}
	ft_free_tab(rgb);
	return (0);
}
