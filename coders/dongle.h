/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jiezhang <jiezhang@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:29:07 by jiezhang          #+#    #+#             */
/*   Updated: 2026/01/21 08:53:15 by jiezhang         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DONGLE_H
# define DONGLE_H

# include <pthread.h>

typedef struct s_dongle
{
	int				id;
	long			last_release;
	int				in_use;
	pthread_mutex_t	mutex;
}	t_dongle;

int			dongle_available(t_dongle *dongle, long cooldown);
void		dongle_set_state(t_dongle *dongle, int in_use_stat);
t_dongle	*dongle_create(int id);
void		dongle_destroy(t_dongle **dongle);
t_dongle	**init_dongles(int num);

#endif