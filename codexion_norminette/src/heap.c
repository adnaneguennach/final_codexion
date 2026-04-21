#include "codexion.h"

void	ft_swap(t_waiter *a, t_waiter *b)
{
	t_waiter	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

void	heap_push(t_waiter *queue, int *size, t_waiter new_ent)
{
	int	i;
	int	parent;

	queue[*size] = new_ent;
	(*size)++;
	i = *size - 1;
	parent = (i - 1) / 2;
	while (i > 0 && queue[i].timestamp < queue[parent].timestamp)
	{
		ft_swap(&queue[i], &queue[parent]);
		i = parent;
		parent = (i - 1) / 2;
	}
}

t_waiter	heap_pop(t_waiter *queue, int *size)
{
	t_waiter	top;
	int			i;
	int			left;
	int			r;
	int			smallest;

	top = queue[0];
	queue[0] = queue[*size - 1];
	(*size)--;
	i = 0;
	while (2 * i + 1 < *size)
	{
		left = 2 * i + 1;
		r = 2 * i + 2;
		smallest = left;
		if (r < *size && queue[r].timestamp < queue[left].timestamp)
			smallest = r;
		if (queue[i].timestamp > queue[smallest].timestamp)
		{
			ft_swap(&queue[i], &queue[smallest]);
			i = smallest;
		}
		else
			break ;
	}
	return (top);
}
