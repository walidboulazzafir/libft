/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wboulazz <wboulazz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 18:11:13 by wboulazz          #+#    #+#             */
/*   Updated: 2026/10/27 12:21:19 by wboulazz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	len_nbr(int n)
{
	int		len;
	long	nb;

	nb = n;
	len = 0;
	if (nb < 0)
	{
		len += 1;
		nb *= -1;
	}
	if (nb == 0)
		len += 1;
	while (nb > 0)
	{
		len++;
		nb /= 10;
	}
	return (len);
}

static char	*zero_itoa(void)
{
	char	*number;

	number = malloc(2);
	if (!number)
		return (NULL);
	number[0] = '0';
	number[1] = '\0';
	return (number);
}

char	*ft_itoa(int n)
{
	char	*number;
	long	nb;
	long	len;

	nb = n;
	len = len_nbr(nb);
	number = malloc(len + 1);
	if (!number)
		return (NULL);
	if (nb == 0)
	{
		return (zero_itoa());
	}
	if (nb < 0)
	{
		nb *= -1;
		number[0] = '-';
	}
	number[len] = '\0';
	while (nb > 0)
	{
		number[--len] = (nb % 10) + '0';
		nb /= 10;
	}
	return (number);
}
