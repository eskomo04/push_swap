/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk_sort.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eskomo <eskomo@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 22:23:38 by eskomo            #+#    #+#             */
/*   Updated: 2026/01/04 22:23:41 by eskomo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	push_initial_to_b(t_stack_node **a, t_stack_node **b)
{
	if (stack_len(*a) > 3)
		pb(a, b);
	if (stack_len(*a) > 3)
		pb(a, b);
}

static void	push_all_to_b(t_stack_node **a, t_stack_node **b)
{
	while (stack_len(*a) > 3)
	{
		set_above_median(*a);
		set_above_median(*b);
		set_targets_a_to_b(*a, *b);
		set_push_cost_a_to_b(*a, *b);
		set_cheapest(*a);
		move_a_to_b(a, b);
	}
}

static void	push_all_to_a(t_stack_node **a, t_stack_node **b)
{
	while (*b)
	{
		set_above_median(*a);
		set_above_median(*b);
		set_targets_b_to_a(*b, *a);
		set_push_cost_b_to_a(*a, *b);
		set_cheapest(*b);
		move_b_to_a(a, b);
	}
}

static void	min_to_top(t_stack_node **a)
{
	t_stack_node	*min_a;

	if (!a || !*a)
		return ;
	set_above_median(*a);
	min_a = find_smallest_or_biggest_value(*a, 's');
	while (*a != min_a)
	{
		if (min_a->above_median)
			ra(a);
		else
			rra(a);
	}
}

void	turk_sort(t_stack_node **a, t_stack_node **b)
{
	if (!a || !*a || stack_len(*a) <= 3 || stack_sorted(*a))
		return ;
	push_initial_to_b(a, b);
	push_all_to_b(a, b);
	sort_three(a);
	push_all_to_a(a, b);
	min_to_top(a);
}
