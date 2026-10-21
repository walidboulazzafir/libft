/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wboulazz <wboulazz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 10:04:43 by wboulazz          #+#    #+#             */
/*   Updated: 2026/10/21 10:09:50 by wboulazz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void ft_putnbr_fd(int n, int fd)
{
    long nb;

    nb = n;

    if(nb < 0)
    {
        ft_putchar_fd('-',fd);
        nb = -nb;
    }
    if(nb >= fd)
    {
        ft_putnbr_fd((nb / 10) , fd);
    }
    ft_putchar_fd((nb % 10) + '0' , fd);
}