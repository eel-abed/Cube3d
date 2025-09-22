/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eel-abed <eel-abed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 19:59:36 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/22 18:20:33 by eel-abed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	ft_free_tab(char **tab)
{
	int	i;

	if (!tab)
		return ;
	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		i++;
	}
	free(tab);
}

int	parse_color(char *line, int *color_dest)
{
	char	**split;
	int		result;

	split = ft_split(line, ' ');
	if (parse_split_validation(split))
	{
		ft_free_tab(split);
		return (1);
	}
	result = process_rgb_conversion(split[1], color_dest);
	ft_free_tab(split);
	return (result);
}

int	parse_map_grid(t_game *game, int fd, char *file_path)
{
	int	map_lines;
	int	max_width;

	map_lines = count_map_lines(fd);
	if (allocate_map_memory(game, map_lines))
		return (1);
	close(fd);
	fd = open_map_file(file_path);
	if (read_map_lines(game, fd, map_lines, &max_width))
		return (1);
	game->map.width = max_width;
	return (0);
}
