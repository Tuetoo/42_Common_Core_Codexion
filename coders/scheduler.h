/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jiezhang <jiezhang@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:29:10 by jiezhang          #+#    #+#             */
/*   Updated: 2026/01/26 07:52:46 by jiezhang         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SCHEDULER_H
# define SCHEDULER_H

# include <pthread.h>

struct					s_coder;
struct					s_dongle;

typedef struct s_coder	t_coder;
typedef struct s_dongle	t_dongle;

typedef struct s_request
{
	t_coder	*coder;
	long	order;
	long	deadline;
}	t_request;

typedef struct s_scheduler
{
	t_dongle		**dongles;
	int				num_dongles;
	int				policy;

	t_request		*queue;
	int				size;
	int				capacity;
	long			next;

	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
}	t_scheduler;

int		init_scheduler(t_scheduler *sched, t_dongle **dongles,
			int num_dongles, int policy);
void	destroy_scheduler(t_scheduler *sched);
int		scheduler_acquire(t_scheduler *sched, t_coder *coder);
void	scheduler_release(t_scheduler *sched, t_coder *coder);
int		sched_request_less(t_request *a, t_request *b, int policy);
void	scheduler_wake_all(t_scheduler *sched);
int		sched_wait(t_scheduler *sched, t_coder *coder);
void	sched_remove_request(t_scheduler *sched, t_coder *coder);
#endif