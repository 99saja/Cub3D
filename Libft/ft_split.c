/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 09:24:37 by sal-bost          #+#    #+#             */
/*   Updated: 2025/12/15 15:51:06 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	count_words(const char *s, char c)
{
	size_t	w;

	w = 0;
	while (*s)
	{
		while (*s && *s == c)
			s++;
		if (*s)
		{
			w++;
			while (*s && *s != c)
				s++;
		}
	}
	return (w);
}

static void	*free_all(char **a, size_t i)
{
	while (i > 0)
	{
		i--;
		free(a[i]);
	}
	free(a);
	return (NULL);
}

static int	fill_words(char **words, char const *s, char c, const char	*copy)
{
	size_t		start;
	size_t		i;

	i = 0;
	while (*s)
	{
		while (*s && *s == c)
			s++;
		if (*s)
		{
			start = s - copy;
			while (*s && *s != c)
				s++;
			words[i] = ft_substr(copy, start, s - (copy + start));
			if (!words[i])
				return (i);
			i++;
		}
	}
	words[i] = NULL;
	return (-1);
}

char	**ft_split(char const *s, char c)
{
	char		**words;
	int			str;
	const char	*copy;

	if (!s)
		return (NULL);
	copy = s;
	words = (char **)malloc((count_words(s, c) + 1) * sizeof(char *));
	if (!words)
		return (NULL);
	str = fill_words(words, s, c, copy);
	if (str != -1)
		return (free_all(words, str));
	return (words);
}
