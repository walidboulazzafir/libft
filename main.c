#include "libft.h"

typedef struct student
{
    char    name[20];
    int     age;
}   student;

void *f(void *content)
{
    student *old;
    student *new;

    old = (student *)content;
    new = malloc(sizeof(student));
    if (!new)
        return (NULL);
    ft_strlcpy(new->name, old->name, sizeof(new->name));
    new->age = old->age + 2;
    return (new);
}

void del(void *content)
{
    free(content);
}

void del_original(void *content)
{
    (void)content;
}

int main()
{
    t_list *head;
    t_list *current;
    t_list *new;
    student std1;
    student std2;
    student std3;

    ft_strlcpy(std1.name, "walid", sizeof(std1.name));
    ft_strlcpy(std2.name, "ilyas", sizeof(std2.name));
    ft_strlcpy(std3.name, "youssef", sizeof(std3.name));
    std1.age = 10;
    std2.age = 20;
    std3.age = 30;
    head = NULL;
    ft_lstadd_back(&head,ft_lstnew(&std1));
    ft_lstadd_back(&head,ft_lstnew(&std2));
    ft_lstadd_back(&head,ft_lstnew(&std3));

    current = head ;
    while (current)
    {
        printf("name : %s   age: %d",((student *)current->content)->name,((student *)current->content)->age);
        printf("\n");
        current = current->next;
    }

    new = ft_lstmap(head,f,del);
    ft_lstclear(&head, del_original);
    current = new;
     while (current)
    {
        printf("name : %s   age: %d",((student *)current->content)->name,((student *)current->content)->age);
        printf("\n");
        current = current->next;
    }
    ft_lstclear(&new,del);
}