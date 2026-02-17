/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jiezhang <jiezhang@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:29:17 by jiezhang          #+#    #+#             */
/*   Updated: 2026/01/26 09:56:25 by jiezhang         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "coder.h"
#include "dongle.h"
#include "codexion.h"
#include "scheduler.h"
#include "utils.h"
#include <unistd.h>
#include <stdlib.h>

static void	cycle(t_coder *coder)
{
	if (scheduler_acquire(coder->sched, coder))
		return ;
	if (ctx_simulation_end(coder->ctx))
		return (scheduler_release(coder->sched, coder));
	log_state(coder, "has taken a dongle");
	if (coder->left != coder->right)
		log_state(coder, "has taken a dongle");
	log_state(coder, "is compiling");
	pthread_mutex_lock(&coder->time_mutex);
	coder->last_compile_start = get_time_ms();
	pthread_mutex_unlock(&coder->time_mutex);
	sleep_ms(coder->ctx->time_to_compile);
	pthread_mutex_lock(&coder->state_mutex);
	coder->compile_count++;
	pthread_mutex_unlock(&coder->state_mutex);
	scheduler_release(coder->sched, coder);
	if (ctx_simulation_end(coder->ctx))
		return ;
	log_state(coder, "is debugging");
	sleep_ms(coder->ctx->time_to_debug);
	if (ctx_simulation_end(coder->ctx))
		return ;
	log_state(coder, "is refactoring");
	sleep_ms(coder->ctx->time_to_refactor);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;
	int		done;

	coder = (t_coder *)arg;
	while (1)
	{
		pthread_mutex_lock(&coder->state_mutex);
		done = (!coder -> alive || coder->compile_count
				>= coder->ctx->number_of_compiles_required);
		pthread_mutex_unlock(&coder->state_mutex);
		if (done)
		{
			pthread_mutex_lock(&coder->state_mutex);
			coder->alive = 0;
			pthread_mutex_unlock(&coder->state_mutex);
			break ;
		}
		if (ctx_simulation_end(coder->ctx))
			break ;
		cycle(coder);
	}
	return (NULL);
}

t_coder	*init_coders(t_context *ctx, t_dongle **dongles, t_scheduler *sched)
{
	t_coder	*coders;
	int		i;

	coders = (t_coder *)malloc(sizeof(t_coder) * ctx->number_of_coders);
	if (!coders)
		return (NULL);
	i = -1;
	while (++i < ctx->number_of_coders)
	{
		coders[i] = (t_coder){.id = i + 1, .compile_count = 0,
			.last_compile_start = ctx->start_time, .alive = 1, .ctx = ctx,
			.sched = sched, .left = dongles[i],
			.right = dongles[(i + 1) % ctx->number_of_coders]};
		if (pthread_mutex_init(&coders[i].time_mutex, NULL) != 0
			|| pthread_mutex_init(&coders[i].state_mutex, NULL))
		{
			while (--i >= 0)
			{
				pthread_mutex_destroy(&coders[i].time_mutex);
				pthread_mutex_destroy(&coders[i].state_mutex);
			}
			return (free(coders), NULL);
		}
	}
	return (coders);
}
