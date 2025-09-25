/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eel-abed <eel-abed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/09 11:53:51 by mafourni          #+#    #+#             */
/*   Updated: 2025/09/25 16:12:40 by eel-abed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*g_keep_line;

char	*ft_keep_line_clean(char *keep_line)
{
	int	j;
	int	i;

	i = 0;
	j = 0;
	while (keep_line[i] != '\n')
		i++;
	i++;
	j = i;
	i = 0;
	while (keep_line[j] != '\0')
		keep_line[i++] = keep_line[j++];
	keep_line[i] = '\0';
	return (keep_line);
}

char	*ft_get_that_line(char *keep_line)
{
	size_t	i;
	char	*line_clean;

	line_clean = NULL;
	i = 0;
	if (!keep_line)
		return (NULL);
	while (keep_line[i] != '\n')
		i++;
	i++;
	line_clean = malloc((sizeof(char) * i + 1));
	ft_strlcpy(line_clean, keep_line, i + 1);
	line_clean[i] = '\0';
	return (line_clean);
}

char	*ft_read_fd(int fd, char *keep_line)
{
	char	buffer[BUFFER_SIZE + 1];
	int		check_read;
	char	*temp;

	check_read = 0;
	check_read = read(fd, buffer, BUFFER_SIZE);
	while (check_read > 0)
	{
		buffer[check_read] = '\0';
		if (!keep_line)
			keep_line = ft_strdup(buffer);
		else
		{
			temp = ft_strjoin(keep_line, buffer);
			free(keep_line);
			keep_line = temp;
		}
		if (ft_strchr(keep_line, '\n') != 0)
			break ;
		check_read = read(fd, buffer, BUFFER_SIZE);
	}
	return (keep_line);
}

char	*get_next_line(int fd)
{
	char		*line;

	if (BUFFER_SIZE <= 0 || fd < 0 || read(fd, 0, 0) < 0)
		return (free(g_keep_line), g_keep_line = NULL, NULL);
	g_keep_line = ft_read_fd(fd, g_keep_line);
	if (ft_strchr(g_keep_line, '\n') == 0)
	{
		if (ft_strlen(g_keep_line) == 0)
		{
			free(g_keep_line);
			g_keep_line = NULL;
		}
		return (line = g_keep_line, g_keep_line = NULL, line);
	}
	line = ft_get_that_line(g_keep_line);
	if (line[0] == '\n' && g_keep_line[1] == '\0')
	{
		if (g_keep_line != NULL)
			free(g_keep_line);
		g_keep_line = NULL;
	}
	else
		ft_keep_line_clean(g_keep_line);
	return (line);
}

void	cleanup_get_next_line(void)
{
	if (g_keep_line)
	{
		free(g_keep_line);
		g_keep_line = NULL;
	}
}
