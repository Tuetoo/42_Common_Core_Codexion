/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jiezhang <jiezhang@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 16:31:18 by jiezhang          #+#    #+#             */
/*   Updated: 2026/01/26 08:58:11 by jiezhang         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MONITOR_H
# define MONITOR_H

struct						s_coder;
struct						s_context;
struct						s_scheduler;

typedef struct s_coder		t_coder;
typedef struct s_context	t_context;
typedef struct s_scheduler	t_scheduler;

typedef struct s_monitor
{
	t_context	*ctx;
	t_coder		*coders;
	t_scheduler	*sched;
}	t_monitor;

void	*monitor_routine(void *arg);

#endif