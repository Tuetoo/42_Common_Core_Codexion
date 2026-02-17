/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jiezhang <jiezhang@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:29:13 by jiezhang          #+#    #+#             */
/*   Updated: 2026/01/24 17:05:35 by jiezhang         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTILS_H
# define UTILS_H

struct						s_coder;
struct						s_context;

typedef struct s_coder		t_coder;
typedef struct s_context	t_context;

long	get_time_ms(void);
void	sleep_ms(long ms);

void	log_state(t_coder *coder, const char *state);
int		parse_args(int argc, char **argv, t_context *ctx);

#endif