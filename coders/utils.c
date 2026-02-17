/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jiezhang <jiezhang@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:29:31 by jiezhang          #+#    #+#             */
/*   Updated: 2026/01/26 08:58:39 by jiezhang         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include "utils.h"
#include "coder.h"
#include <sys/time.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	sleep_ms(long ms)
{
	struct timespec	ts;

	if (ms <= 0)
		return ;
	ts.tv_sec = ms / 1000;
	ts.tv_nsec = (ms % 1000) * 1000000L;
	while (nanosleep(&ts, &ts) == -1)
		;
}

void	log_state(t_coder *coder, const char *state)
{
	long	timestamp;

	pthread_mutex_lock(&coder->ctx->log_mutex);
	timestamp = get_time_ms() - coder->ctx->start_time;
	printf("%ld %d %s\n", timestamp, coder->id, state);
	pthread_mutex_unlock(&coder->ctx->log_mutex);
}

static long	ft_atol(const char *str)
{
	long	result;
	int		sign;
	int		i;

	result = 0;
	sign = 1;
	i = 0;
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		result = result * 10 + (str[i] - '0');
		i++;
	}
	return (result * sign);
}

int	parse_args(int argc, char **argv, t_context *ctx)
{
	if (argc != 9)
		return (0);
	ctx->number_of_coders = atoi(argv[1]);
	ctx->time_to_burnout = ft_atol(argv[2]);
	ctx->time_to_compile = ft_atol(argv[3]);
	ctx->time_to_debug = ft_atol(argv[4]);
	ctx->time_to_refactor = ft_atol(argv[5]);
	ctx->number_of_compiles_required = atoi(argv[6]);
	ctx->dongle_cooldown = ft_atol(argv[7]);
	if (ctx->number_of_coders <= 0 || ctx->time_to_burnout < 0
		|| ctx->time_to_compile < 0 || ctx->time_to_debug < 0
		|| ctx->time_to_refactor < 0 || ctx->number_of_compiles_required < 0
		|| ctx->dongle_cooldown < 0)
		return (0);
	if (strcmp(argv[8], "fifo") == 0)
		ctx->scheduler = CODEX_SCHED_FIFO;
	else if (strcmp(argv[8], "edf") == 0)
		ctx->scheduler = CODEX_SCHED_EDF;
	else
		return (0);
	return (1);
}
