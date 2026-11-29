/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mde-alme <mde-alme@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 13:59:28 by mde-alme          #+#    #+#             */
/*   Updated: 2026/11/29 18:29:06 by mde-alme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	ft_strlen(const char *str)
{
	int	c;

	c = 0;
	while (str[c])
	{
		c++;
	}
	return (c);
}
char	*ft_strdup(const char *s)
{
	int		s_l;
	char	*dup;
	int		c;

	s_l = ft_strlen(s);
	dup = (char *)malloc((s_l + 1) * sizeof(const char));
	if (!dup)
		return (NULL);
	c = 0;
	while (s[c])
	{
		dup[c] = s[c];
		c++;
	}
	dup[c] = 0;
	return (dup);
}
char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*s3;
	size_t	s3_l;
	size_t	i;
	size_t	j;

	if (!s1 || !s2)
		return (NULL);
	s3_l = ft_strlen(s1) + ft_strlen(s2);
	s3 = (char *)malloc((s3_l + 1) * sizeof(char));
	if (!s3)
		return (NULL);
	i = 0;
	while (s1[i])
	{
		s3[i] = s1[i];
		i++;
	}
	j = 0;
	while (s2[j])
	{
		s3[i + j] = s2[j];
		j++;
	}
	s3[i + j] = 0;
	return (s3);
}
char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*sub;
	size_t	c;
	size_t	s_l;

	if (!s)
		return (NULL);
	s_l = ft_strlen(s);
	if (start >= s_l)
		return (ft_strdup(""));
	if (len > s_l - start)
		len = s_l - start;
	sub = (char *)malloc((len + 1) * sizeof(char));
	if (!sub)
		return (NULL);
	c = 0;
	while (c < len)
	{
		sub[c] = s[start + c];
		c++;
	}
	sub[c] = 0;
	return (sub);
}
char	*ft_strchr(const char *s, int c)
{
	while (*s)
	{
		if (*s == (char)c)
			return ((char *)s);
		s++;
	}
	if (*s == (char)c)
		return ((char *)s);
	return (0);
}
char	*ft_strtrim(char const *s1, char const *set)
{
	char	*trim;
	size_t	bg;
	size_t	en;

	bg = 0;
	while (ft_strchr(set, s1[bg]))
		bg++;
	en = ft_strlen(s1) - 1;
	while (ft_strchr(set, s1[en]))
		en--;
	trim = ft_substr(s1, bg, en - bg + 1);
	return (trim);
}
