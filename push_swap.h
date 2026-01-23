/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eskomo <eskomo@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 04:26:37 by eskomo            #+#    #+#             */
/*   Updated: 2026/01/22 04:43:01 by eskomo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "libft/libft.h"
# include <limits.h>
# include <stdbool.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_stack_node
{
	struct s_stack_node	*next;
	struct s_stack_node	*prev;
	struct s_stack_node	*target;
	bool				above_median;
	bool				cheapest;
	int					value;
	int					push_cost;
}						t_stack_node;

// src
// Operations
void					pa(t_stack_node **a, t_stack_node **b);
void					pb(t_stack_node **a, t_stack_node **b);

void					rra(t_stack_node **a);
void					rrb(t_stack_node **b);
void					rrr(t_stack_node **a, t_stack_node **b);

void					ra(t_stack_node **a);
void					rb(t_stack_node **b);
void					rr(t_stack_node **a, t_stack_node **b);

void					sa(t_stack_node **a);
void					sb(t_stack_node **b);
void					ss(t_stack_node **a, t_stack_node **b);

// sort_algo
// cost_a_to_b.c
int						position_of_a_node(t_stack_node *stack,
							t_stack_node *node);
int						rotations_to_top(t_stack_node *stack,
							t_stack_node *node);
void					set_above_median(t_stack_node *stack);
void					set_push_cost_a_to_b(t_stack_node *a, t_stack_node *b);
void					set_cheapest(t_stack_node *stack);
// cost_b_to_a.c
void					set_push_cost_b_to_a(t_stack_node *a, t_stack_node *b);
// move_a_to_b.c
t_stack_node			*find_cheapest_node(t_stack_node *stack);
void					move_a_to_b(t_stack_node **a, t_stack_node **b);
// move_b_to_a.c
void					move_b_to_a(t_stack_node **a, t_stack_node **b);
// set_metadata.c
t_stack_node			*find_smallest_or_biggest_value(t_stack_node *stack,
							char type);
void					set_targets_a_to_b(t_stack_node *a, t_stack_node *b);
void					set_targets_b_to_a(t_stack_node *b, t_stack_node *a);
// turk_sort.c
void					turk_sort(t_stack_node **a, t_stack_node **b);
// errors_checker.c
int						error_syntax(char *str_n);
int						error_duplicate(t_stack_node *a, int n);
void					free_stack(t_stack_node **stack);
void					free_errors(t_stack_node **a);
// push_swap.c
int						stack_len(t_stack_node *lst);
void					free_argv(char **argv);
void					printList(t_stack_node *head);
// sort_three.c
void					sort_three(t_stack_node **a);
void					select_sort(t_stack_node **stack_a,
							t_stack_node **stack_b);
// stack_init.c
long					ft_atol(const char *str);
bool					stack_sorted(t_stack_node *stack);
void					stack_init(t_stack_node **a, char **argv);
void					append_node(t_stack_node **stack, int nbr);
#endif