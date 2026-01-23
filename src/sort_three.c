/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_three.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eskomo <eskomo@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 23:31:23 by eskomo            #+#    #+#             */
/*   Updated: 2026/01/04 23:31:26 by eskomo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_three(t_stack_node **a)
{
	t_stack_node	*biggest;

	biggest = find_smallest_or_biggest_value(*a, 'b');
	if (*a == biggest)
		ra(a);
	else if ((*a)->next == biggest)
		rra(a);
	if ((*a)->value > (*a)->next->value)
		sa(a);
}

void	select_sort(t_stack_node **stack_a, t_stack_node **stack_b)
{
	if (!stack_sorted(*stack_a))
	{
		if (stack_len(*stack_a) == 2)
			sa(stack_a);
		else if (stack_len(*stack_a) == 3)
			sort_three(stack_a);
		else
			turk_sort(stack_a, stack_b);
	}
}
