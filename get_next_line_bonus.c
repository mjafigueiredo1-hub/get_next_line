/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mde-alme <mde-alme@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 11:44:23 by mde-alme          #+#    #+#             */
/*   Updated: 2026/12/01 13:12:10 by mde-alme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

int	ft_find_newline(char *stash)
{
	int	i;

	if (!stash)
		return (-1);
	i = 0;
	while (stash[i])
	{
		if (stash[i] == '\n')
			return (i);
		i++;
	}
	return (-1);
}
char	*ft_append_buf(char *stash, char *buf)
{
	char	*aux;

	if (!stash)
		stash = ft_strdup("");
	if (!stash)
		return (NULL);
	aux = stash;
	stash = ft_strjoin(aux, buf);
	free(aux);
	return (stash);
}
char	*ft_read_to_stash(int fd, char *stash)
{
	char	*buf;
	ssize_t	bytes_read;

	buf = malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buf)
		return (free(stash), NULL);
	bytes_read = 1;
	while (ft_find_newline(stash) == -1 && bytes_read > 0)
	{
		bytes_read = read(fd, buf, BUFFER_SIZE);
		if (bytes_read == -1)
			return (free(buf), free(stash), NULL);
		if (bytes_read == 0)
			break ;
		buf[bytes_read] = '\0';
		stash = ft_append_buf(stash, buf);
		if (!stash)
			return (free(buf), NULL);
	}
	return (free(buf), stash);
}

char	*get_next_line(int fd)
{
	static char	*stash[1024];
	char		*next_line;
	char		*aux;
	int			nl_idx;

	if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0)
		return (NULL);
	stash[fd] = ft_read_to_stash(fd, stash[fd]);
	if (!stash[fd] || !stash[fd][0])
		return (free(stash[fd]), stash[fd] = NULL, NULL);
	nl_idx = ft_find_newline(stash[fd]);
	if (nl_idx == -1)
		nl_idx = ft_strlen(stash[fd]) - 1;
	next_line = ft_substr(stash[fd], 0, nl_idx + 1);
	aux = stash[fd];
	stash[fd] = ft_substr(aux, nl_idx + 1, ft_strlen(aux) - (nl_idx + 1));
	free(aux);
	if (!stash[fd])
		return (free(next_line), NULL);
	return (next_line);
}