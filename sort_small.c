/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zesarayc <zesarayc@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/10 19:47:00 by zesarayc          #+#    #+#             */
/*   Updated: 2026/09/11 21:42:56 by zesarayc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_three(t_node **a, t_bench *bench)
{
	int	first;
	int	second;
	int	third;

	if (is_sorted(*a))
		return ;
	first = (*a)->index;
	second = (*a)->next->index;
	third = (*a)->next->next->index;
	if (first > second && second < third && first < third)
		sa(a, bench);
	else if (first > second && second > third)
	{
		sa(a, bench);
		rra(a, bench);
	}
	else if (first > second && second < third && first > third)
		ra(a, bench);
	else if (first < second && second > third && first < third)
	{
		sa(a, bench);
		ra(a, bench);
	}
	else if (first < second && second > third && first > third)
		rra(a, bench);
}

static void	min_to_b(t_node **a, t_node **b, t_bench *bench, int target_idx)
{
	size_t	pos;
	size_t	size;

	pos = get_position(*a, target_idx);
	size = (size_t)stack_size(*a);
	if (pos <= size / 2)
	{
		while ((*a)->index != target_idx)
			ra(a, bench);
	}
	else
	{
		while ((*a)->index != target_idx)
			rra(a, bench);
	}
	pb(a, b, bench);
}

void	sort_small(t_node **a, t_node **b, t_bench *bench)
{
	size_t	size;

	if (is_sorted(*a))
		return ;
	size = (size_t)stack_size(*a);
	if (size <= 1)
		return ;
	if (size == 2)
	{
		if ((*a)->index > (*a)->next->index)
			sa(a, bench);
		return ;
	}
	if (size == 3)
	{
		sort_three(a, bench);
		return ;
	}
	if (size >= 4)
		min_to_b(a, b, bench, 0);
	if (size == 5)
		min_to_b(a, b, bench, 1);
	sort_three(a, bench);
	while (*b)
		pa(a, b, bench);
}
