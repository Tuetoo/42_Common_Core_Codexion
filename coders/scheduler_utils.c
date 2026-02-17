/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jiezhang <jiezhang@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 19:34:14 by jiezhang          #+#    #+#             */
/*   Updated: 2026/01/26 15:32:13 by jiezhang         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "scheduler.h"
#include "coder.h"
#include "dongle.h"
#include "codexion.h"
#include "heap.h"
#include "utils.h"
#include <sys/time.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

int	sched_request_less(t_request *a, t_request *b, int policy)
{
	if (policy == CODEX_SCHED_EDF)
	{
		if (a->deadline != b->deadline)
			return (a->deadline < b->deadline);
		// return (a->order < b->order);
		return (a->coder->id > b->coder->id);
	}
	return (a->order < b->order);
}

static int	sched_check_ready_and_fit(t_scheduler *sched, int i,
	int *set, int n)
{
	t_coder		*c;
	int			j;

	c = sched->queue[i].coder;
	if (!dongle_available(c->left, c->ctx->dongle_cooldown))
		return (0);
	if (!dongle_available(c->right, c->ctx->dongle_cooldown))
		return (0);
	j = 0;
	while (j < n)
	{
		if (sched->queue[i].coder->left == sched->queue[set[j]].coder->left
			|| sched->queue[i].coder->left == sched->queue[set[j]].coder->right
			|| sched->queue[i].coder->right == sched->queue[set[j]].coder->left
			|| sched->queue[i].coder->right
			== sched->queue[set[j]].coder->right)
			return (0);
		j++;
	}
	return (1);
}

static int	find_and_check_selected(t_scheduler *sched, t_coder *coder)
{
	int	set[1024];
	int	n;
	int	best;
	int	i;

	n = 0;
	while (n < sched->num_dongles / 2 && n < 1024)
	{
		best = -1;
		i = 0;
		while (i < sched->size)
		{
			if (sched_check_ready_and_fit(sched, i, set, n)
				&& (best == -1 || sched_request_less(&sched->queue[i],
						&sched->queue[best], sched->policy)))
				best = i;
			i++;
		}
		if (best == -1)
			break ;
		if (sched->queue[best].coder == coder)
			return (1);
		set[n++] = best;
	}
	return (0);
}

int	sched_wait(t_scheduler *sched, t_coder *coder)
{
	struct timespec	ts;
	long			timeout_ms;

	while (!find_and_check_selected(sched, coder))
	{
		if (ctx_simulation_end(coder->ctx))
			return (1);
		timeout_ms = get_time_ms() + 10;
		ts.tv_sec = timeout_ms / 1000;
		ts.tv_nsec = (timeout_ms % 1000) * 1000000;
		pthread_cond_timedwait(&sched->cond, &sched->mutex, &ts);
	}
	return (0);
}

void	sched_remove_request(t_scheduler *sched, t_coder *coder)
{
	int	idx;
	int	i;

	idx = -1;
	i = 0;
	while (i < sched->size)
	{
		if (sched->queue[i].coder == coder)
		{
			idx = i;
			break ;
		}
		i++;
	}
	if (idx < 0 || idx >= sched->size)
		return ;
	sched->queue[idx] = sched->queue[sched->size - 1];
	sched->size--;
	if (sched->size <= 1)
		return ;
	heap_up(sched->queue, idx, sched->policy);
	heap_down(sched->queue, sched->size, sched->policy, idx);
}
