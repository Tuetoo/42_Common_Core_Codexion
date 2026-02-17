/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jiezhang <jiezhang@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:29:20 by jiezhang          #+#    #+#             */
/*   Updated: 2026/01/26 12:52:35 by jiezhang         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include "coder.h"
#include "dongle.h"
#include "monitor.h"
#include "scheduler.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static int	init_context(t_context *ctx)
{
	ctx->start_time = get_time_ms();
	ctx->simulation_end = 0;
	if (pthread_mutex_init(&ctx->log_mutex, NULL) != 0)
		return (0);
	if (pthread_mutex_init(&ctx->end_mutex, NULL) != 0)
		return (pthread_mutex_destroy(&ctx->log_mutex), 0);
	return (1);
}

static int	run_simulation(t_context *ctx, t_coder *coders, t_monitor *monitor)
{
	pthread_t	monitor_thread;
	int			i;

	if (ctx->number_of_coders == 1)
		return (sleep_ms(ctx->time_to_burnout),
			printf("%ld %d burned out\n",
				get_time_ms() - ctx->start_time, coders[0].id), 1);
	i = -1;
	while (++i < ctx->number_of_coders)
	{
		if (pthread_create(&coders[i].thread, NULL, coder_routine,
				&coders[i]) != 0)
			return (0);
		usleep(2);
	}
	if (pthread_create(&monitor_thread, NULL, monitor_routine, monitor) != 0)
		return (0);
	i = -1;
	while (++i < ctx->number_of_coders)
		pthread_join(coders[i].thread, NULL);
	pthread_join(monitor_thread, NULL);
	return (1);
}

static void	cleanup_all(t_context *ctx, t_coder *coders, t_dongle **dongles,
		t_scheduler *sched)
{
	int	i;

	if (coders)
	{
		i = 0;
		while (i < ctx->number_of_coders)
		{
			pthread_mutex_destroy(&coders[i].time_mutex);
			pthread_mutex_destroy(&coders[i].state_mutex);
			i++;
		}
		free(coders);
	}
	if (dongles)
	{
		i = 0;
		while (i < ctx->number_of_coders)
			dongle_destroy(&dongles[i++]);
		free(dongles);
	}
	if (sched)
		destroy_scheduler(sched);
	pthread_mutex_destroy(&ctx->log_mutex);
	pthread_mutex_destroy(&ctx->end_mutex);
}

int	ctx_simulation_end(t_context *ctx)
{
	int	end;

	if (!ctx)
		return (1);
	pthread_mutex_lock(&ctx->end_mutex);
	end = ctx->simulation_end;
	pthread_mutex_unlock(&ctx->end_mutex);
	return (end);
}

int	main(int argc, char **argv)
{
	t_context	ctx;
	t_dongle	**dongles;
	t_coder		*coders;
	t_scheduler	sched;
	t_monitor	monitor;

	if (!parse_args(argc, argv, &ctx))
		return (printf("Error: Invalid arguments\n"), 1);
	if (!init_context(&ctx))
		return (printf("Error: Failed to initialize context\n"), 1);
	dongles = init_dongles(ctx.number_of_coders);
	if (!dongles)
		return (printf("Error: Failed to initialize dongles\n"), 1);
	if (!init_scheduler(&sched, dongles, ctx.number_of_coders, ctx.scheduler))
		return (cleanup_all(&ctx, NULL, dongles, NULL),
			printf("Error: Failed to initialize scheduler\n"), 1);
	coders = init_coders(&ctx, dongles, &sched);
	if (!coders)
		return (cleanup_all(&ctx, NULL, dongles, &sched),
			printf("Error: Failed to initialize coders\n"), 1);
	monitor = (t_monitor){&ctx, coders, &sched};
	if (!run_simulation(&ctx, coders, &monitor))
		return (cleanup_all(&ctx, coders, dongles, &sched),
			printf("Error: Simulation failed\n"), 1);
	return (cleanup_all(&ctx, coders, dongles, &sched), 0);
}
