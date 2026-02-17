/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jiezhang <jiezhang@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/11 15:58:19 by jiezhang          #+#    #+#             */
/*   Updated: 2026/01/26 12:28:34 by jiezhang         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HEAP_H
# define HEAP_H

struct						s_request;

typedef struct s_request	t_request;

void	heap_up(t_request *queue, int i, int policy);
void	heap_down(t_request *queue, int size, int policy, int i);

#endif
