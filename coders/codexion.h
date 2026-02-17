/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jiezhang <jiezhang@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:29:04 by jiezhang          #+#    #+#             */
/*   Updated: 2026/01/24 17:06:05 by jiezhang         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>

# define CODEX_SCHED_FIFO	0
# define CODEX_SCHED_EDF	1

typedef struct s_context
{
	int				number_of_coders;
	long			time_to_burnout;
	long			time_to_compile;
	long			time_to_debug;
	long			time_to_refactor;
	int				number_of_compiles_required;
	long			dongle_cooldown;
	int				scheduler;

	long			start_time;
	int				simulation_end;

	pthread_mutex_t	log_mutex;
	pthread_mutex_t	end_mutex;

}	t_context;

int	ctx_simulation_end(t_context *ctx);

#endif