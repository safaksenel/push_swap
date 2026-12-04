/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zesarayc <zesarayc@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/02 14:52:00 by zesarayc          #+#    #+#             */
/*   Updated: 2026/09/11 21:28:20 by zesarayc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <stdlib.h>

typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

typedef enum e_strategy
{
	STRATEGY_ADAPTIVE = 0,
	STRATEGY_SIMPLE,
	STRATEGY_MEDIUM,
	STRATEGY_COMPLEX
}	t_strategy;

typedef struct s_bench
{
	int			enabled;
	int			sa_count;
	int			sb_count;
	int			ss_count;
	int			pa_count;
	int			pb_count;
	int			ra_count;
	int			rb_count;
	int			rr_count;
	int			rra_count;
	int			rrb_count;
	int			rrr_count;
	int			total_ops;
	double		disorder;
	t_strategy	strategy;
}	t_bench;

void	pa(t_node **a, t_node **b, t_bench *bench);
void	pb(t_node **a, t_node **b, t_bench *bench);
void	sa(t_node **a, t_bench *bench);
void	sb(t_node **b, t_bench *bench);
void	ss(t_node **a, t_node **b, t_bench *bench);
void	ra(t_node **a, t_bench *bench);
void	rb(t_node **b, t_bench *bench);
void	rr(t_node **a, t_node **b, t_bench *bench);
void	rra(t_node **a, t_bench *bench);
void	rrb(t_node **b, t_bench *bench);
void	rrr(t_node **a, t_node **b, t_bench *bench);
t_node	*node_new(int value);
void	stack_add_back(t_node **stack, t_node *new_node);
void	stack_add_front(t_node **stack, t_node *new_node);
t_node	*stack_last(t_node *stack);
int		stack_size(t_node *stack);
void	stack_clear(t_node **stack);
void	assign_indices(t_node *stack);
int		has_duplicates(t_node *a);
int		is_valid_number(const char *str);
void	free_split(char **split);
void	error_exit(t_node **a, t_node **b);
double	compute_disorder(t_node *a);
int		is_sorted(t_node *a);
long long	ft_atol(const char *nptr);
int		ft_isdigit(int c);
char	**ft_split(char const *s, char c);
char	*ft_strtrim(char const *s1, char const *set);
char	*ft_substr(char const *s, unsigned int start, size_t len);
char	*ft_strdup(const char *s);
size_t	ft_strlen(const char *s);
int		ft_strcmp(const char *s1, const char *s2);
int		parse_args(int argc, char **argv, t_node **a, t_bench *bench);
void	selection_sort(t_node **a, t_node **b, t_bench *bench);
void	chunk_sort(t_node **a, t_node **b, t_bench *bench);
void	radix_sort(t_node **a, t_node **b, t_bench *bench);
void	sort_small(t_node **a, t_node **b, t_bench *bench);
void	sort_three(t_node **a, t_bench *bench);
size_t	get_position(t_node *stack, int target_index);
void	ft_putstr_fd(int fd, const char *s);
void	ft_putnbr_fd(int fd, int n);
void	ft_putdouble2_fd(int fd, double d);

#endif
