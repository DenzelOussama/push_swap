
#include "../push_swap.h"
#include "../push_swap.h"

static void add_stack_node(t_stack **stack, int n)
{
    t_stack *new;
    t_stack *last;

    new = malloc(sizeof(t_stack));
    if (!new)
        return ;
    new->n = n;
    if (!*stack)
    {
        new->next = new;
        new->prev = new;
        *stack = new;
    }
    else
    {
        last = (*stack)->prev;
        new->next = *stack;
        new->prev = last;
        last->next = new;
        (*stack)->prev = new;
    }
}

static void print_stack(t_stack *stack)
{
    t_stack *current;

    if (!stack)
    {
        printf("Empty\n");
        return ;
    }
    current = stack;
    while (1)
    {
        printf("%d ", current->n);
        current = current->next;
        if (current == stack)
            break ;
    }
    printf("\n");
}

static void free_stack(t_stack **stack)
{
    t_stack *current;
    t_stack *next;

    if (!stack || !*stack)
        return ;
    current = *stack;
    while (1)
    {
        next = current->next;
        free(current);
        if (next == *stack)
            break ;
        current = next;
    }
    *stack = NULL;
}

int main(int argc, char **argv)
{
    t_hold_list *head;
    t_hold_list *result;
    t_list *current;
    t_container stacks;

    head = malloc(sizeof(t_hold_list));
    if (!head)
        return (1);
    ft_init(&head);
    tozero(&stacks);
    result = parsing(argc, argv, &head);
    if (!result)
    {
        printf("Error\n");
        free(head);
        return (1);
    }
    current = result->start;
    while (current)
    {
        add_stack_node(&stacks.a, current->number);
        current = current->next;
    }
    printf("Stack A: ");
    print_stack(stacks.a);
    printf("Stack B: ");
    print_stack(stacks.b);
    free_stack(&stacks.a);
    free_stack(&stacks.b);
    return (0);
}
