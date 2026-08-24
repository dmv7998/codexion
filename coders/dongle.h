/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmavrovo <dmavrovo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/24 19:36:16 by dmavrovo          #+#    #+#             */
/*   Updated: 2026/08/24 19:36:26 by dmavrovo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DONGLE_H
# define DONGLE_H

# include <pthread.h>
# include "scheduler.h"
# include "stop.h"

typedef struct s_dongle
{
	pthread_mutex_t	lock;
	pthread_cond_t	cond;
	int				held;
	long			free_since;
	long			cooldown_ms;
	int				scheduler;
	long			arrival_counter;
	t_pqueue		queue;
}	t_dongle;

int		dongle_init(t_dongle *d, long cooldown_ms, int scheduler);
void	dongle_destroy(t_dongle *d);
int		dongle_acquire(t_dongle *d, int coder_id, long deadline, t_stop *stop);
void	dongle_release(t_dongle *d);

#endif