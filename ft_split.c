/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wboulazz <wboulazz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 14:28:52 by wboulazz          #+#    #+#             */
/*   Updated: 2026/10/27 09:13:39 by wboulazz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	issep(char s, char c)
{
	return (s == c);
}

static int	count_word(const char *s, char c)
{
	int	i;
	int	words;

	i = 0;
	words = 0;
	while (s[i])
	{
		while (s[i] && issep(s[i], c))
			i++;
		if (s[i])
		{
			words++;
			while (s[i] && !issep(s[i], c))
				i++;
		}
	}
	return (words);
}

static char	**is_fail(char **newtab, int j)
{
	while (j > 0)
	{
		j--;
		free(newtab[j]);
	}
	free(newtab);
	return (NULL);
}

static int	fill_words(char **newtab, char const *s, char c, int *count)
{
	int	i;
	int	j;
	int	start;

	*count = 0;
	i = 0;
	j = 0;
	while (s[i])
	{
		while (s[i] && issep(s[i], c))
			i++;
		if (s[i])
		{
			start = i;
			while (s[i] && !issep(s[i], c))
				i++;
			newtab[j] = ft_substr(s, start, i - start);
			if (!newtab[j])
				return (0);
			j++;
			(*count)++;
		}
	}
	newtab[j] = NULL;
	return (1);
}

char	**ft_split(char const *s, char c)
{
	char	**newtab;
	int		words;
	int		allocted;

	if (!s)
		return (NULL);
	words = count_word(s, c);
	allocted = 0;
	newtab = malloc((words + 1) * sizeof(char *));
	if (!newtab)
		return (NULL);
	if (!fill_words(newtab, s, c, &allocted))
		return (is_fail(newtab, allocted));
	return (newtab);
}
