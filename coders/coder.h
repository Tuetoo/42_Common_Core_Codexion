/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jiezhang <jiezhang@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:28:59 by jiezhang          #+#    #+#             */
/*   Updated: 2026/01/14 07:34:34 by jiezhang         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODER_H
# define CODER_H

# include <pthread.h>

struct						s_context;
struct						s_dongle;
struct						s_scheduler;

typedef struct s_context	t_context;
typedef struct s_dongle		t_dongle;
typedef struct s_scheduler	t_scheduler;

typedef struct s_coder
{
	int				id;
	int				compile_count;
	long			last_compile_start;

	int				alive;
	pthread_mutex_t	time_mutex;
	pthread_mutex_t	state_mutex;

	t_context		*ctx;
	t_scheduler		*sched;
	t_dongle		*left;
	t_dongle		*right;
	pthread_t		thread;
}	t_coder;

void	*coder_routine(void *arg);
t_coder	*init_coders(t_context *ctx, t_dongle **dongles, t_scheduler *sched);

#endif