/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wboulazz <wboulazz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 09:17:39 by wboulazz          #+#    #+#             */
/*   Updated: 2026/10/17 10:49:02 by wboulazz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "libft.h"
#include <stdio.h>

char *ft_substr(char const *s, unsigned int start,size_t len)
{
    char *substr;
    size_t i;
    size_t slen;
    
    slen = ft_strlen(s);
    i = 0 ;
    if(s == NULL||start > slen)
    {
        return(NULL);
    }
    else{
        if((start + len < slen)){
        substr = malloc(len + 1);
        }else{
        substr = malloc(slen - start + 1);
        }
        if(!substr)
            return NULL;
        while(i < len)
        {
            substr[i] = s[start + i];
            i++;
        }
    }
    return(substr);
}

int main(void)
{
    char str[30] = "walid";
    char *s2 = ft_substr(str,20,5);

    printf("%s \n",s2);
}