/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mafourni <mafourni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 19:59:36 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/25 22:07:13 by mafourni         ###   ########.fr       */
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

char	*trim_whitespace(char *str)
{
	char	*start;
	char	*end;
	char	*result;
	int		len;

	if (!str)
		return (NULL);
	start = str;
	while (*start && (*start == ' ' || *start == '\t'))
		start++;
	if (*start == '\0')
		return (ft_strdup(""));
	end = start + ft_strlen(start) - 1;
	while (end > start && (*end == ' ' || *end == '\t' || *end == '\n'))
		end--;
	len = end - start + 1;
	result = malloc(len + 1);
	if (!result)
		return (NULL);
	ft_memcpy(result, start, len);
	result[len] = '\0';
	return (result);
}

int	is_empty_line(char *line)
{
	int	i;

	if (!line)
		return (1);
	i = 0;
	while (line[i])
	{
		if (line[i] != ' ' && line[i] != '\t' && line[i] != '\n')
			return (0);
		i++;
	}
	return (1);
}

char	*extract_rgb_part(char *trimmed_line, char **identifier)
{
	if (trimmed_line[0] == 'F' || trimmed_line[0] == 'C')
	{
		*identifier = malloc(2);
		if (!*identifier)
			return (NULL);
		(*identifier)[0] = trimmed_line[0];
		(*identifier)[1] = '\0';
		return (trimmed_line + 1);
	}
	return (NULL);
}

char	*clean_rgb_string(char *rgb_part)
{
	char	*cleaned_rgb;
	int		i;
	int		j;

	cleaned_rgb = malloc(ft_strlen(rgb_part) + 1);
	if (!cleaned_rgb)
		return (NULL);
	i = 0;
	j = 0;
	while (rgb_part[i])
	{
		if (rgb_part[i] != ' ' && rgb_part[i] != '\t')
			cleaned_rgb[j++] = rgb_part[i];
		i++;
	}
	cleaned_rgb[j] = '\0';
	return (cleaned_rgb);
}

// int	parse_color(char *line, int *color_dest)
// {
// 	char	*trimmed_line;
// 	char	*identifier;
// 	char	*rgb_part;
// 	char	*cleaned_rgb;
// 	int		result;

// 	trimmed_line = trim_whitespace(line);
// 	if (!trimmed_line)
// 		return (1);
// 	rgb_part = extract_rgb_part(trimmed_line, &identifier);
// 	if (!rgb_part)
// 	{
// 		free(trimmed_line);
// 		return (1);
// 	}
// 	cleaned_rgb = clean_rgb_string(rgb_part);
// 	if (!cleaned_rgb)
// 		return(free(identifier),free(trimmed_line),1);
// 	result = process_rgb_conversion(cleaned_rgb, color_dest);
// 	free(identifier);
// 	free(cleaned_rgb);
// 	free(trimmed_line);
// 	return (result);
// }

// int	parse_map_grid(t_game *game, int fd, char *file_path)
// {
// 	int	map_lines;
// 	int	max_width;

// 	map_lines = count_map_lines(fd);
// 	if (allocate_map_memory(game, map_lines))
// 		return (1);
// 	close(fd);
// 	fd = open_map_file(file_path);
// 	if (read_map_lines(game, fd, map_lines, &max_width))
// 	{
// 		close(fd);
// 		return (1);
// 	}
// 	game->map.width = max_width;
// 	close(fd);
// 	return (0);
// }
