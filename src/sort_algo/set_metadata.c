/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_metadata.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eskomo <eskomo@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 22:23:26 by eskomo            #+#    #+#             */
/*   Updated: 2026/01/04 22:23:29 by eskomo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_stack_node	*find_smallest_or_biggest_value(t_stack_node *stack, char type)
{
	t_stack_node	*small_big;

	if (!stack)
		return (NULL);
	small_big = stack;
	if (type == 's')
	{
		while (stack)
		{
			if (stack->value < small_big->value)
				small_big = stack;
			stack = stack->next;
		}
	}
	else if (type == 'b')
	{
		while (stack)
		{
			if (stack->value > small_big->value)
				small_big = stack;
			stack = stack->next;
		}
	}
	return (small_big);
}

static t_stack_node	*find_target_in_b_for_a(t_stack_node *b, int value_a)
{
	t_stack_node	*current;
	t_stack_node	*best_target_in_b;
	t_stack_node	*min_b;
	t_stack_node	*max_b;

	if (!b)
		return (NULL);
	min_b = find_smallest_or_biggest_value(b, 's');
	max_b = find_smallest_or_biggest_value(b, 'b');
	if (value_a < min_b->value || value_a > max_b->value)
		return (max_b);
	current = b;
	best_target_in_b = NULL;
	while (current)
	{
		if (current->value > value_a && (!best_target_in_b
				|| current->value < best_target_in_b->value))
			best_target_in_b = current;
		current = current->next;
	}
	if (!best_target_in_b)
		return (max_b);
	return (best_target_in_b);
}

void	set_targets_a_to_b(t_stack_node *a, t_stack_node *b)
{
	while (a)
	{
		a->target = find_target_in_b_for_a(b, a->value);
		a = a->next;
	}
}

static t_stack_node	*find_target_in_a_for_b(t_stack_node *a, int value_b)
{
	t_stack_node	*current;
	t_stack_node	*best;
	t_stack_node	*min_a;

	if (!a)
		return (NULL);
	min_a = find_smallest_or_biggest_value(a, 's');
	current = a;
	best = NULL;
	while (current)
	{
		if (current->value > value_b && (!best || current->value < best->value))
			best = current;
		current = current->next;
	}
	if (!best)
		return (min_a);
	return (best);
}

void	set_targets_b_to_a(t_stack_node *b, t_stack_node *a)
{
	while (b)
	{
		b->target = find_target_in_a_for_b(a, b->value);
		b = b->next;
	}
}
