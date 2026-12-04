/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   radix_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zesarayc <zesarayc@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 18:30:00 by ahmsenel          #+#    #+#             */
/*   Updated: 2026/09/11 21:40:21 by zesarayc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static size_t	get_max_bits(size_t max_index)
{
	size_t	bits;

	bits = 0;
	while ((max_index >> bits) != 0)
		bits++;
	return (bits);
}

static void	radix_sort_steps(t_node **a, t_node **b, t_bench *bench)
{
	size_t	tour;
	size_t	i;
	size_t	size;
	size_t	max_bit;

	tour = 0;
	size = stack_size(*a);
	max_bit = get_max_bits(size - 1);
	while (tour < max_bit)
	{
		i = 0;
		while (i++ < size)
		{
			if (((*a)->index >> tour) & 1)
				ra(a, bench);
			else
				pb(a, b, bench);
		}
		while (*b)
			pa(a, b, bench);
		tour++;
	}
}

void	radix_sort(t_node **a, t_node **b, t_bench *bench)
{
	if (stack_size(*a) <= 5)
	{
		sort_small(a, b, bench);
		return ;
	}
	radix_sort_steps(a, b, bench);
}
