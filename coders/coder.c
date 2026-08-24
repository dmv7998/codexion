/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmavrovo <dmavrovo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/24 19:25:42 by dmavrovo          #+#    #+#             */
/*   Updated: 2026/08/24 19:25:54 by dmavrovo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "coder.h"
#include "utils.h"

void	coder_init(t_coder *c, t_dongle *left, t_dongle *right, t_args *args)
{
	c->left = left;
	c->right = right;
	c->args = args;
	c->last_compile_start = get_time_ms();
	c->compile_count = 0;
	pthread_mutex_init(&c->progress_lock, NULL);
}

static void	select_dongles(t_coder *c, t_dongle **first, t_dongle **second)
{
	if (c->left < c->right)
	{
		*first = c->left;
		*second = c->right;
	}
	else
	{
		*first = c->right;
		*second = c->left;
	}
}

static int	take_dongles(t_coder *c, long deadline)
{
	t_dongle	*first;
	t_dongle	*second;

	select_dongles(c, &first, &second);
	if (dongle_acquire(first, c->id, deadline, c->stop) != 0)
		return (-1);
	log_event(c->logger, get_time_ms() - c->start_time,
		c->id, "has taken a dongle");
	if (dongle_acquire(second, c->id, deadline, c->stop) != 0)
	{
		dongle_release(first);
		return (-1);
	}
	log_event(c->logger, get_time_ms() - c->start_time,
		c->id, "has taken a dongle");
	return (0);
}

static int	compile(t_coder *c)
{
	long	deadline;
	long	now;

	deadline = c->last_compile_start + c->args->time_to_burnout;
	if (take_dongles(c, deadline) != 0)
		return (-1);
	pthread_mutex_lock(&c->progress_lock);
	c->last_compile_start = get_time_ms();
	now = c->last_compile_start;
	pthread_mutex_unlock(&c->progress_lock);
	log_event(c->logger, now - c->start_time, c->id, "is compiling");
	sleep_ms(c->args->time_to_compile);
	dongle_release(c->left);
	if (c->right != c->left)
		dongle_release(c->right);
	pthread_mutex_lock(&c->progress_lock);
	c->compile_count++;
	pthread_mutex_unlock(&c->progress_lock);
	return (0);
}

void	*coder_run(void *arg)
{
	t_coder	*c;

	c = (t_coder *)arg;
	while (!stop_check(c->stop))
	{
		if (compile(c) != 0)
			break ;
		if (stop_check(c->stop))
			break ;
		log_event(c->logger, get_time_ms() - c->start_time,
			c->id, "is debugging");
		sleep_ms(c->args->time_to_debug);
		if (stop_check(c->stop))
			break ;
		log_event(c->logger, get_time_ms() - c->start_time,
			c->id, "is refactoring");
		sleep_ms(c->args->time_to_refactor);
	}
	return (NULL);
}
