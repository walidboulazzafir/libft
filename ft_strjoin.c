/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wboulazz <wboulazz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 13:00:39 by wboulazz          #+#    #+#             */
/*   Updated: 2026/10/17 13:21:34 by wboulazz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdio.h>

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*n_string;
	size_t	slen1;
	size_t	slen2;
	size_t	i;

	slen1 = ft_strlen(s1);
	slen2 = ft_strlen(s2);
	n_string = malloc(slen1 + slen2 + 1);
	if (!n_string)
		return (NULL);
	i = 0;
	while (s1[i])
	{
		n_string[i] = s1[i];
		i++;
	}
	i = 0;
	while (s2[i])
	{
		n_string[slen1 + i] = s2[i];
		i++;
	}
	n_string[slen1 + i] = '\0';
	return (n_string);
}
