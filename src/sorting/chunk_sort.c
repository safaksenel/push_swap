/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunk_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zesarayc <zesarayc@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 18:30:00 by ahmsenel          #+#    #+#             */
/*   Updated: 2026/09/11 21:26:04 by zesarayc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static size_t	calculate_root(t_node *a)
{
	int	size;
	int	x;

	size = stack_size(a);
	x = 1;
	while (x * x <= size)
		x++;
	return (x);
}

static void	elsefunc(t_node **b, t_bench *bench, int max)
{
	if (get_position(*b, max) <= (size_t)stack_size(*b) / 2)
		rb(b, bench);
	else
		rrb(b, bench);
}

static void	find_biggest(t_node **a, t_node **b, t_bench *bench)
{
	int	max;
	int	pushed_next;

	pushed_next = 0;
	while (*b)
	{
		max = stack_size(*b) - 1 + pushed_next;
		if ((*b)->index == max)
		{
			pa(a, b, bench);
			if (pushed_next)
			{
				sa(a, bench);
				pushed_next = 0;
			}
		}
		else if (!pushed_next && (*b)->index == max - 1)
		{
			pa(a, b, bench);
			pushed_next = 1;
		}
		else
			elsefunc(b, bench, max);
	}
}

static void	f(t_node **a, t_node **b, t_bench *bench, int window_size)
{
	int	current_index;

	current_index = 0;
	while (*a)
	{
		if ((*a)->index <= current_index)
		{
			pb(a, b, bench);
			current_index++;
			if (*a && (*a)->index > (current_index + window_size))
				rr(a, b, bench);
			else
				rb(b, bench);
		}
		else if ((*a)->index <= (current_index + window_size))
		{
			pb(a, b, bench);
			current_index++;
		}
		else
			ra(a, bench);
	}
}

void	chunk_sort(t_node **a, t_node **b, t_bench *bench)
{
	int	window_size;

	if (stack_size(*a) <= 3)
	{
		sort_small(a, b, bench);
		return ;
	}
	window_size = calculate_root(*a);
	f(a, b, bench, window_size);
	find_biggest(a, b, bench);
}
