/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouskha <mbouskha@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 15:58:39 by mbouskha          #+#    #+#             */
/*   Updated: 2025/11/26 10:04:31 by mbouskha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line.h"

static int	read_check(char **line, int fd)
{
	char	*buffer;
	char	*tmp;
	int		n;

	n = 1;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (1);
	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (1);
	while (!ft_strchr(*line, '\n') && n > 0)
	{
		n = read(fd, buffer, BUFFER_SIZE);
		if (n == 0 || n == -1)
			return (free(buffer), 1);
		buffer[n] = '\0';
		tmp = *line;
		*line = ft_strjoin(*line, buffer);
		free(tmp);
		if (!*line)
			return (free(buffer), 1);
	}
	return (free(buffer), 0);
}

static int	indexing(char **line, char **rest)
{
	char	*tmp;
	size_t	ind;

	if (!ft_strchr(*line, '\n'))
		return (0);
	ind = ft_strchr(*line, '\n') - *line;
	if (ind < ft_strlen(*line))
	{
		free(*rest);
		*rest = ft_substr(*line, ind + 1, ft_strlen(*line) - (ind + 1));
		if (!*rest)
			return (1);
		tmp = *line;
		*line = ft_substr(*line, 0, ind + 1);
		free(tmp);
		if (!*line)
			return (1);
	}
	if (**rest == '\0')
	{
		free(*rest);
		*rest = NULL;
	}
	return (0);
}

char	*ft_free(char *line, char **rest)
{
	free(*rest);
	*rest = NULL;
	free(line);
	return (NULL);
}

char	*get_next_line(int fd)
{
	static char	*rest;
	char		*line;

	if (!rest)
		rest = ft_strdup("");
	line = ft_strdup(rest);
	if (!line)
		return (ft_free(line, &rest));
	if (!ft_strchr(line, '\n'))
	{
		if (read_check(&line, fd))
		{
			free(rest);
			rest = NULL;
			if (!line || *line == '\0')
				return (free(line), NULL);
		}
	}
	if (indexing(&line, &rest))
		return (ft_free(line, &rest));
	return (line);
}
