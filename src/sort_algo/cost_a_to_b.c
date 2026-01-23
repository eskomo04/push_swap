/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cost_a_to_b.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eskomo <eskomo@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 22:22:05 by eskomo            #+#    #+#             */
/*   Updated: 2026/01/04 22:22:07 by eskomo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	set_above_median(t_stack_node *stack)
{
	int	len;
	int	i;

	len = stack_len(stack);
	i = 0;
	while (stack)
	{
		if (i <= len / 2)
			stack->above_median = true;
		else
			stack->above_median = false;
		stack = stack->next;
		i++;
	}
}

int	position_of_a_node(t_stack_node *stack, t_stack_node *node)
{
	int	position;

	position = 0;
	while (stack)
	{
		if (stack == node)
			return (position);
		stack = stack->next;
		position++;
	}
	return (0);
}

int	rotations_to_top(t_stack_node *stack, t_stack_node *node)
{
	int	len;
	int	position;

	if (!stack || !node)
		return (0);
	len = stack_len(stack);
	position = position_of_a_node(stack, node);
	if (position <= (len / 2))
		return (position);
	else
		return (len - position);
}

void	set_push_cost_a_to_b(t_stack_node *a, t_stack_node *b)
{
	t_stack_node	*current;
	int				rotations_a;
	int				rotations_b;

	current = a;
	while (current)
	{
		rotations_a = rotations_to_top(a, current);
		rotations_b = rotations_to_top(b, current->target);
		if (b && current->target
			&& (current->above_median == current->target->above_median))
		{
			if (rotations_a > rotations_b)
				current->push_cost = rotations_a + 1;
			else if (rotations_a <= rotations_b)
				current->push_cost = rotations_b + 1;
		}
		else
			current->push_cost = rotations_a + rotations_b + 1;
		current = current->next;
	}
}

void	set_cheapest(t_stack_node *stack)
{
	t_stack_node	*cheapest;
	int				min_cost;

	if (!stack)
		return ;
	cheapest = stack;
	min_cost = stack->push_cost;
	while (stack)
	{
		stack->cheapest = false;
		if (stack->push_cost < min_cost)
		{
			min_cost = stack->push_cost;
			cheapest = stack;
		}
		stack = stack->next;
	}
	cheapest->cheapest = true;
}
