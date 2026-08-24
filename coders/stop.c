/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stop.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmavrovo <dmavrovo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/24 19:45:03 by dmavrovo          #+#    #+#             */
/*   Updated: 2026/08/24 19:45:37 by dmavrovo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "stop.h"

int	stop_init(t_stop *s)
{
	s->flag = 0;
	return (pthread_mutex_init(&s->lock, NULL));
}

void	stop_destroy(t_stop *s)
{
	pthread_mutex_destroy(&s->lock);
}

void	stop_set(t_stop *s)
{
	pthread_mutex_lock(&s->lock);
	s->flag = 1;
	pthread_mutex_unlock(&s->lock);
}

int	stop_check(t_stop *s)
{
	int	val;

	pthread_mutex_lock(&s->lock);
	val = s->flag;
	pthread_mutex_unlock(&s->lock);
	return (val);
}
