/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahmsenel <ahmsenel@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 16:39:10 by ahmsenel          #+#    #+#             */
/*   Updated: 2026/09/07 16:49:25 by ahmsenel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rra(t_node **a, t_bench *bench)
{
	t_node	*last;
	t_node	*first;

	if (!a || !*a || !(*a)->next)
		return ;
	first = *a;
	last = stack_last(*a);
	last->prev->next = NULL;
	last->prev = NULL;
	last->next = first;
	first->prev = last;
	*a = last;
	if (bench)
		bench->rra_count += 1;
	write(1, "rra\n", 4);
}

void	rrb(t_node **b, t_bench *bench)
{
	t_node	*last;
	t_node	*first;

	if (!b || !*b || !(*b)->next)
		return ;
	first = *b;
	last = stack_last(*b);
	last->prev->next = NULL;
	last->prev = NULL;
	last->next = first;
	first->prev = last;
	*b = last;
	if (bench)
		bench->rrb_count += 1;
	write(1, "rrb\n", 4);
}

void	rrr(t_node **a, t_node **b, t_bench *bench)
{
	rra(a, bench);
	rrb(b, bench);
}
