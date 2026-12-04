/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahmsenel <ahmsenel@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/03 22:30:23 by ahmsenel          #+#    #+#             */
/*   Updated: 2026/09/07 15:56:27 by ahmsenel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	pa(t_node **a, t_node **b, t_bench *bench)
{
	t_node	*top_b;

	if (!b || !*b || !a)
		return ;
	top_b = *b;
	*b = top_b->next;
	if (*b)
		(*b)->prev = NULL;
	top_b->next = *a;
	top_b->prev = NULL;
	if (*a)
		(*a)->prev = top_b;
	*a = top_b;
	if (bench)
		bench->pa_count += 1;
	write(1, "pa\n", 3);
}

void	pb(t_node **a, t_node **b, t_bench *bench)
{
	t_node	*top_a;

	if (!a || !*a || !b)
		return ;
	top_a = *a;
	*a = top_a->next;
	if (*a)
		(*a)->prev = NULL;
	top_a->next = *b;
	top_a->prev = NULL;
	if (*b)
		(*b)->prev = top_a;
	*b = top_a;
	if (bench)
		bench->pb_count += 1;
	write(1, "pb\n", 3);
}
