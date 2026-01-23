/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_a_to_b.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eskomo <eskomo@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 22:22:21 by eskomo            #+#    #+#             */
/*   Updated: 2026/01/04 22:22:34 by eskomo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
Assumptions (preconditions) before calling move_a_to_b():
*set_above_median(*a) and set_above_median(*b) have been called
*targets and costs computed
*set_cheapest(*a) has marked exactly one node as cheapest = true
*/
t_stack_node	*find_cheapest_node(t_stack_node *stack)
{
	while (stack)
	{
		if (stack->cheapest)
			return (stack);
		stack = stack->next;
	}
	return (NULL);
}

static void	rotate_both_to_targets(t_stack_node **a, t_stack_node **b,
		t_stack_node *cheap)
{
	while ((*a) != cheap && (*b) != cheap->target)
	{
		if (cheap->above_median)
			rr(a, b);
		else
			rrr(a, b);
	}
}

static void	rotate_a_to_node(t_stack_node **a, t_stack_node *node)
{
	while (*a != node)
	{
		if (node->above_median)
			ra(a);
		else
			rra(a);
	}
}

static void	rotate_b_to_node(t_stack_node **b, t_stack_node *node)
{
	while (*b != node)
	{
		if (node->above_median)
			rb(b);
		else
			rrb(b);
	}
}

void	move_a_to_b(t_stack_node **a, t_stack_node **b)
{
	t_stack_node	*cheap;

	cheap = find_cheapest_node(*a);
	if (!cheap)
		return ;
	if (*b && cheap->target
		&& (cheap->above_median == cheap->target->above_median))
		rotate_both_to_targets(a, b, cheap);
	set_above_median(*a);
	set_above_median(*b);
	rotate_a_to_node(a, cheap);
	if (*b && cheap->target)
		rotate_b_to_node(b, cheap->target);
	pb(a, b);
}
