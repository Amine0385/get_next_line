/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouskha <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/26 09:27:13 by mbouskha          #+#    #+#             */
/*   Updated: 2025/11/26 10:01:35 by mbouskha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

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
	free(buffer);
	return (0);
}

static int	indexing(char **line, char **rest)
{
	size_t	n;
	char	*tmp;

	if (!ft_strchr(*line, '\n'))
		return (0);
	n = ft_strchr(*line, '\n') - *line;
	if (n < ft_strlen(*line))
	{
		free(*rest);
		*rest = ft_substr(*line, n + 1, ft_strlen(*line) - (n + 1));
		if (!*rest)
			return (1);
		tmp = *line;
		*line = ft_substr(*line, 0, n + 1);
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
	char		*line;
	static char	*rest[1024];

	if (!rest[fd])
		rest[fd] = ft_strdup("");
	line = ft_strdup(rest[fd]);
	if (!line)
		return (ft_free(line, &rest[fd]));
	if (!ft_strchr(line, '\n'))
	{
		if (read_check(&line, fd))
		{
			free(rest[fd]);
			rest[fd] = NULL;
			if (!line || *line == '\0')
				return (free(line), NULL);
		}
	}
	if (indexing(&line, &rest[fd]))
		return (ft_free(line, &rest[fd]));
	return (line);
}
