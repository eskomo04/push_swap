/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_b_to_a.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eskomo <eskomo@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 22:22:49 by eskomo            #+#    #+#             */
/*   Updated: 2026/01/04 22:22:52 by eskomo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rotate_both_to_targets(t_stack_node **a, t_stack_node **b,
		t_stack_node *cheap)
{
	while ((*b) != cheap && (*a) != cheap->target)
	{
		if (cheap->above_median)
			rr(a, b);
		else
			rrr(a, b);
	}
}

static void	rotate_a_till_node(t_stack_node **a, t_stack_node *node)
{
	while ((*a) != node)
	{
		if (node->above_median)
			ra(a);
		else
			rra(a);
	}
}

static void	rotate_b_till_node(t_stack_node **b, t_stack_node *node)
{
	while ((*b) != node)
	{
		if (node->above_median)
			rb(b);
		else
			rrb(b);
	}
}

void	move_b_to_a(t_stack_node **a, t_stack_node **b)
{
	t_stack_node	*cheap;

	cheap = find_cheapest_node(*b);
	if (!cheap)
		return ;
	if (*a && cheap->target
		&& (cheap->above_median == cheap->target->above_median))
		rotate_both_to_targets(a, b, cheap);
	set_above_median(*a);
	set_above_median(*b);
	if (*a && cheap->target)
		rotate_a_till_node(a, cheap->target);
	rotate_b_till_node(b, cheap);
	pa(a, b);
}
