/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jiezhang <jiezhang@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:29:23 by jiezhang          #+#    #+#             */
/*   Updated: 2026/01/21 08:52:49 by jiezhang         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dongle.h"
#include "utils.h"
#include <stdlib.h>

int	dongle_available(t_dongle *dongle, long cooldown)
{
	int		available;
	long	now;

	if (!dongle)
		return (0);
	pthread_mutex_lock(&dongle->mutex);
	now = get_time_ms();
	available = 0;
	if (!dongle->in_use && (now - dongle->last_release >= cooldown))
		available = 1;
	pthread_mutex_unlock(&dongle->mutex);
	return (available);
}

void	dongle_set_state(t_dongle *dongle, int in_use_state)
{
	if (!dongle)
		return ;
	pthread_mutex_lock(&dongle->mutex);
	dongle->in_use = in_use_state;
	if (!in_use_state)
		dongle->last_release = get_time_ms();
	pthread_mutex_unlock(&dongle->mutex);
}

t_dongle	*dongle_create(int id)
{
	t_dongle	*dongle;

	dongle = malloc(sizeof(t_dongle));
	if (!dongle)
		return (NULL);
	dongle->id = id;
	dongle->in_use = 0;
	dongle->last_release = 0;
	if (pthread_mutex_init(&dongle->mutex, NULL) != 0)
		return (free(dongle), NULL);
	return (dongle);
}

void	dongle_destroy(t_dongle **dongle)
{
	if (!dongle || !*dongle)
		return ;
	pthread_mutex_destroy(&(*dongle)->mutex);
	free(*dongle);
	*dongle = NULL;
}

t_dongle	**init_dongles(int num)
{
	t_dongle	**dongles;
	int			i;

	dongles = malloc(sizeof(t_dongle *) * num);
	if (!dongles)
		return (NULL);
	i = 0;
	while (i < num)
	{
		dongles[i] = dongle_create(i + 1);
		if (!dongles[i])
		{
			while (--i >= 0)
				dongle_destroy(&dongles[i]);
			return (free(dongles), NULL);
		}
		i++;
	}
	return (dongles);
}
