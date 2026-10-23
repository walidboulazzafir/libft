#include "libft.h"
#include <stdio.h>

int main(void)
{
    t_list *root;
    int v = 11;
    int v2 = 12;
    int v3 = 13;
    int *p = &v;
    int *p2 = &v2;
    int *p3 = &v3;

    root = malloc(sizeof(t_list));
    root->next = malloc(sizeof(t_list));
    root->next->next = malloc(sizeof(t_list));

    root->content = p;
    root->next->content = p2;
    root->next->next->content = p3;

    printf("%d \n",ft_lstsize(root));
    while (root != NULL)
    {
        printf("%d - ",*(int *)root->content);
        root = root->next;
    }
    printf("NULL \n");
    return (0);
}