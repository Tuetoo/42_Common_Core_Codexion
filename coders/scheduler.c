/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jiezhang <jiezhang@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:29:25 by jiezhang          #+#    #+#             */
/*   Updated: 2026/01/26 10:12:12 by jiezhang         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "scheduler.h"
#include "coder.h"
#include "dongle.h"
#include "codexion.h"
#include "heap.h"
#include "utils.h"
#include <stdlib.h>
#include <sys/time.h>

int	init_scheduler(t_scheduler *sched, t_dongle **dongles,
		int num, int policy)
{
	sched->dongles = dongles;
	sched->num_dongles = num;
	sched->policy = policy;
	sched->capacity = num * 2;
	sched->queue = (t_request *)malloc(sizeof(t_request) * sched->capacity);
	if (!sched->queue)
		return (0);
	sched->size = 0;
	sched->next = 0;
	if (pthread_mutex_init(&sched->mutex, NULL) != 0)
		return (free(sched->queue), 0);
	if (pthread_cond_init(&sched->cond, NULL) != 0)
		return (pthread_mutex_destroy(&sched->mutex), free(sched->queue), 0);
	return (1);
}

void	destroy_scheduler(t_scheduler *sched)
{
	if (!sched)
		return ;
	if (sched->queue)
		free(sched->queue);
	pthread_mutex_destroy(&sched->mutex);
	pthread_cond_destroy(&sched->cond);
}

void	scheduler_wake_all(t_scheduler *sched)
{
	if (!sched)
		return ;
	pthread_mutex_lock(&sched->mutex);
	pthread_cond_broadcast(&sched->cond);
	pthread_mutex_unlock(&sched->mutex);
}

int	scheduler_acquire(t_scheduler *sched, t_coder *coder)
{
	long		deadline;

	if (!sched || !coder)
		return (0);
	pthread_mutex_lock(&sched->mutex);
	if (sched->size >= sched->capacity)
		return (pthread_mutex_unlock(&sched->mutex), 1);
	pthread_mutex_lock(&coder->time_mutex);
	deadline = coder->last_compile_start + coder->ctx->time_to_burnout;
	pthread_mutex_unlock(&coder->time_mutex);
	sched->queue[sched->size] = (t_request){coder, sched->next++, deadline};
	heap_up(sched->queue, sched->size, sched->policy);
	sched->size++;
	pthread_cond_broadcast(&sched->cond);
	if (sched_wait(sched, coder))
		return (sched_remove_request(sched, coder),
			pthread_cond_broadcast(&sched->cond),
			pthread_mutex_unlock(&sched->mutex), 1);
	dongle_set_state(coder->left, 1);
	if (coder->left != coder->right)
		dongle_set_state(coder->right, 1);
	sched_remove_request(sched, coder);
	pthread_cond_broadcast(&sched->cond);
	return (pthread_mutex_unlock(&sched->mutex), 0);
}

void	scheduler_release(t_scheduler *sched, t_coder *coder)
{
	if (!sched || !coder)
		return ;
	pthread_mutex_lock(&sched->mutex);
	dongle_set_state(coder->left, 0);
	if (coder->left != coder->right)
		dongle_set_state(coder->right, 0);
	pthread_cond_broadcast(&sched->cond);
	pthread_mutex_unlock(&sched->mutex);
}
