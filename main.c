#include "libft.h"
#include <stdio.h>

void test_function(unsigned int i, char *c)
{
    (void)i;
    if (*c >= 'a' && *c <= 'z')
    *c = *c - 32;
}
int main(void)
{
    char test[] = "hello world";
    ft_striteri(test, test_function);
    printf("Result: %s\n", test);
    return (0);
}