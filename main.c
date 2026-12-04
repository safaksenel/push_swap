/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zesarayc <zesarayc@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/02 14:59:00 by zesarayc          #+#    #+#             */
/*   Updated: 2026/09/11 21:07:56 by zesarayc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	print_bench_ops(t_bench *bench)
{
	ft_putstr_fd(2, "[bench] Operations breakdown:\n");
	ft_putstr_fd(2, "[bench]   sa: ");
	ft_putnbr_fd(2, bench->sa_count);
	ft_putstr_fd(2, ", sb: ");
	ft_putnbr_fd(2, bench->sb_count);
	ft_putstr_fd(2, ", ss: ");
	ft_putnbr_fd(2, bench->ss_count);
	ft_putstr_fd(2, "\n[bench]   pa: ");
	ft_putnbr_fd(2, bench->pa_count);
	ft_putstr_fd(2, ", pb: ");
	ft_putnbr_fd(2, bench->pb_count);
	ft_putstr_fd(2, "\n[bench]   ra: ");
	ft_putnbr_fd(2, bench->ra_count);
	ft_putstr_fd(2, ", rb: ");
	ft_putnbr_fd(2, bench->rb_count);
	ft_putstr_fd(2, ", rr: ");
	ft_putnbr_fd(2, bench->rr_count);
	ft_putstr_fd(2, "\n[bench]   rra: ");
	ft_putnbr_fd(2, bench->rra_count);
	ft_putstr_fd(2, ", rrb: ");
	ft_putnbr_fd(2, bench->rrb_count);
	ft_putstr_fd(2, ", rrr: ");
	ft_putnbr_fd(2, bench->rrr_count);
	ft_putstr_fd(2, "\n");
}

static void	print_bench(t_bench *bench, const char *strat, const char *comp)
{
	if (!bench->enabled)
		return ;
	bench->total_ops = bench->sa_count + bench->sb_count + bench->ss_count
		+ bench->pa_count + bench->pb_count + bench->ra_count
		+ bench->rb_count + bench->rr_count + bench->rra_count
		+ bench->rrb_count + bench->rrr_count;
	ft_putstr_fd(2, "[bench] Disorder: ");
	ft_putdouble2_fd(2, bench->disorder * 100.0);
	ft_putstr_fd(2, "%\n[bench] Strategy: ");
	ft_putstr_fd(2, strat);
	ft_putstr_fd(2, " (");
	ft_putstr_fd(2, comp);
	ft_putstr_fd(2, ")\n[bench] Total operations: ");
	ft_putnbr_fd(2, bench->total_ops);
	ft_putstr_fd(2, "\n");
	print_bench_ops(bench);
}

static t_strategy	resolve_strategy(t_bench *bench)
{
	t_strategy	strat;

	strat = bench->strategy;
	if (strat == STRATEGY_ADAPTIVE)
	{
		if (bench->disorder < 0.20)
			strat = STRATEGY_SIMPLE;
		else if (bench->disorder < 0.50)
			strat = STRATEGY_MEDIUM;
		else
			strat = STRATEGY_COMPLEX;
	}
	return (strat);
}

static void	execute_strategy(t_node **a, t_node **b, t_bench *bench)
{
	t_strategy	strat;

	strat = resolve_strategy(bench);
	if (strat == STRATEGY_SIMPLE)
	{
		selection_sort(a, b, bench);
		print_bench(bench, "Simple", "O(n^2)");
	}
	else if (strat == STRATEGY_MEDIUM)
	{
		chunk_sort(a, b, bench);
		print_bench(bench, "Medium", "O(n sqrt(n))");
	}
	else
	{
		radix_sort(a, b, bench);
		print_bench(bench, "Complex", "O(n log n)");
	}
}

int	main(int argc, char **argv)
{
	t_node	*stack_a;
	t_node	*stack_b;
	t_bench	bench;

	if (argc < 2)
		return (0);
	stack_a = NULL;
	stack_b = NULL;
	bench = (t_bench){0};
	if (!parse_args(argc, argv, &stack_a, &bench))
	{
		write(2, "Error\n", 6);
		stack_clear(&stack_a);
		return (1);
	}
	if (!stack_a)
		return (0);
	bench.disorder = compute_disorder(stack_a);
	if (!is_sorted(stack_a))
		execute_strategy(&stack_a, &stack_b, &bench);
	else if (bench.enabled)
		print_bench(&bench, "Already Sorted", "O(1)");
	stack_clear(&stack_a);
	stack_clear(&stack_b);
	return (0);
}
