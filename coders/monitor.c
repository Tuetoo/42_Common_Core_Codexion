/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jiezhang <jiezhang@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 16:32:57 by jiezhang          #+#    #+#             */
/*   Updated: 2026/01/26 08:57:00 by jiezhang         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "monitor.h"
#include "codexion.h"
#include "coder.h"
#include "utils.h"
#include <unistd.h>
#include "scheduler.h"

static int	check_burnout(t_monitor *monitor)
{
	int		i;
	long	elapsed;

	i = -1;
	while (++i < monitor->ctx->number_of_coders)
	{
		pthread_mutex_lock(&monitor->coders[i].time_mutex);
		elapsed = get_time_ms() - monitor->coders[i].last_compile_start;
		pthread_mutex_unlock(&monitor->coders[i].time_mutex);
		if (elapsed >= monitor->ctx->time_to_burnout)
		{
			pthread_mutex_lock(&monitor->coders[i].state_mutex);
			if (monitor->coders[i].alive)
			{
				monitor->coders[i].alive = 0;
				log_state(&monitor->coders[i], "burned out");
			}
			pthread_mutex_unlock(&monitor->coders[i].state_mutex);
			pthread_mutex_lock(&monitor->ctx->end_mutex);
			monitor->ctx->simulation_end = 1;
			pthread_mutex_unlock(&monitor->ctx->end_mutex);
			return (scheduler_wake_all(monitor->sched), 1);
		}
	}
	return (0);
}

static int	check_completion(t_monitor *monitor)
{
	int	i;
	int	count;

	i = 0;
	while (i < monitor->ctx->number_of_coders)
	{
		pthread_mutex_lock(&monitor->coders[i].state_mutex);
		count = monitor->coders[i].compile_count;
		pthread_mutex_unlock(&monitor->coders[i].state_mutex);
		if (count < monitor->ctx->number_of_compiles_required)
			return (0);
		i++;
	}
	pthread_mutex_lock(&monitor->ctx->end_mutex);
	monitor->ctx->simulation_end = 1;
	pthread_mutex_unlock(&monitor->ctx->end_mutex);
	scheduler_wake_all(monitor->sched);
	return (1);
}

static long	get_min_deadline(t_monitor *monitor)
{
	long	min_time;
	long	coder_time;
	int		i;

	min_time = monitor->ctx->time_to_burnout;
	i = 0;
	while (i < monitor->ctx->number_of_coders)
	{
		pthread_mutex_lock(&monitor->coders[i].time_mutex);
		coder_time = monitor->coders[i].last_compile_start
			+ monitor->ctx->time_to_burnout - get_time_ms();
		pthread_mutex_unlock(&monitor->coders[i].time_mutex);
		if (coder_time < min_time)
			min_time = coder_time;
		i++;
	}
	return (min_time);
}

void	*monitor_routine(void *arg)
{
	t_monitor	*monitor;
	long		sleep_time;

	monitor = (t_monitor *)arg;
	while (1)
	{
		if (check_burnout(monitor) || check_completion(monitor))
			return (NULL);
		sleep_time = get_min_deadline(monitor);
		if (sleep_time > 1)
			sleep_ms(sleep_time - 1);
	}
	return (NULL);
}
