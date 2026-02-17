/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jiezhang <jiezhang@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/11 15:58:23 by jiezhang          #+#    #+#             */
/*   Updated: 2026/01/26 12:29:23 by jiezhang         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "heap.h"
#include "codexion.h"
#include "scheduler.h"

static void	swap_requests(t_request *a, t_request *b)
{
	t_request	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

void	heap_up(t_request *queue, int i, int policy)
{
	int	parent;

	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (!sched_request_less(&queue[i], &queue[parent], policy))
			break ;
		swap_requests(&queue[i], &queue[parent]);
		i = parent;
	}
}

static int	find_smallest(t_request *queue, int i, int size, int policy)
{
	int	left;
	int	right;
	int	smallest;

	smallest = i;
	left = 2 * i + 1;
	right = 2 * i + 2;
	if (left < size && sched_request_less(&queue[left],
			&queue[smallest], policy))
		smallest = left;
	if (right < size && sched_request_less(&queue[right],
			&queue[smallest], policy))
		smallest = right;
	return (smallest);
}

void	heap_down(t_request *queue, int size, int policy, int i)
{
	int	smallest;

	while (1)
	{
		smallest = find_smallest(queue, i, size, policy);
		if (smallest == i)
			break ;
		swap_requests(&queue[i], &queue[smallest]);
		i = smallest;
	}
}
