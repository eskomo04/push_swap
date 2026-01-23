/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cost_b_to_a.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eskomo <eskomo@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 22:22:13 by eskomo            #+#    #+#             */
/*   Updated: 2026/01/04 22:22:14 by eskomo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Precondition before calling:
** - set_above_median(a) and set_above_median(b) already called
** - set_targets_b_to_a(a, b) already called (so every b node has target in A)
*/
void	set_push_cost_b_to_a(t_stack_node *a, t_stack_node *b)
{
	t_stack_node	*cur;
	int				rot_a;
	int				rot_b;

	cur = b;
	while (cur)
	{
		rot_b = rotations_to_top(b, cur);
		rot_a = rotations_to_top(a, cur->target);
		if (a && cur->target
			&& (cur->above_median == cur->target->above_median))
		{
			if (rot_a > rot_b)
				cur->push_cost = rot_a + 1;
			else
				cur->push_cost = rot_b + 1;
		}
		else
			cur->push_cost = rot_a + rot_b + 1;
		cur = cur->next;
	}
}
