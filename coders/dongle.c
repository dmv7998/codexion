/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmavrovo <dmavrovo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/24 19:35:37 by dmavrovo          #+#    #+#             */
/*   Updated: 2026/08/24 19:35:54 by dmavrovo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dongle.h"
#include "utils.h"

int	dongle_init(t_dongle *d, long cooldown_ms, int scheduler)
{
	d->held = 0;
	d->free_since = 0;
	d->cooldown_ms = cooldown_ms;
	d->scheduler = scheduler;
	d->arrival_counter = 0;
	pqueue_init(&d->queue);
	if (pthread_mutex_init(&d->lock, NULL) != 0)
		return (-1);
	if (pthread_cond_init(&d->cond, NULL) != 0)
	{
		pthread_mutex_destroy(&d->lock);
		return (-1);
	}
	return (0);
}

void	dongle_destroy(t_dongle *d)
{
	pthread_mutex_destroy(&d->lock);
	pthread_cond_destroy(&d->cond);
}

static void	wait_turn(t_dongle *d, int coder_id, t_stop *stop)
{
	struct timespec	ts;

	while (d->held || get_time_ms() - d->free_since < d->cooldown_ms
		|| pqueue_peek_min(&d->queue) != coder_id)
	{
		if (stop_check(stop))
			return ;
		if (!d->held && get_time_ms() < d->free_since + d->cooldown_ms)
		{
			ms_to_timespec(d->free_since + d->cooldown_ms, &ts);
			pthread_cond_timedwait(&d->cond, &d->lock, &ts);
		}
		else
			pthread_cond_wait(&d->cond, &d->lock);
	}
}

int	dongle_acquire(t_dongle *d, int coder_id, long deadline, t_stop *stop)
{
	int	stopped;

	pthread_mutex_lock(&d->lock);
	if (d->scheduler == SCHEDULER_FIFO)
		deadline = d->arrival_counter++;
	pqueue_push(&d->queue, coder_id, deadline);
	wait_turn(d, coder_id, stop);
	stopped = stop_check(stop);	
	if (stopped)
		pqueue_remove(&d->queue, coder_id);
	else
	{
		pqueue_pop_min(&d->queue);
		d->held = coder_id;
	}
	pthread_mutex_unlock(&d->lock);
	return (stopped * -1);
}

void	dongle_release(t_dongle *d)
{
	pthread_mutex_lock(&d->lock);
	d->held = 0;
	d->free_since = get_time_ms();
	pthread_cond_broadcast(&d->cond);
	pthread_mutex_unlock(&d->lock);
}
