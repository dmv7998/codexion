/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmavrovo <dmavrovo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/24 19:39:33 by dmavrovo          #+#    #+#             */
/*   Updated: 2026/08/24 19:39:47 by dmavrovo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "monitor.h"
#include "simulation.h"
#include "utils.h"

static int	check_burnout(t_sim *sim)
{
	int		i;
	long	now;
	long	last;

	now = get_time_ms();
	i = 0;
	while (i < sim->args.number_of_coders)
	{
		pthread_mutex_lock(&sim->coders[i].progress_lock);
		last = sim->coders[i].last_compile_start;
		pthread_mutex_unlock(&sim->coders[i].progress_lock);
		if (now - last >= sim->args.time_to_burnout)
		{
			log_event(&sim->logger, now - sim->start_time,
				sim->coders[i].id, "burned out");
			return (1);
		}
		i++;
	}
	return (0);
}

static int	check_all_done(t_sim *sim)
{
	int	i;
	int	count;

	i = 0;
	while (i < sim->args.number_of_coders)
	{
		pthread_mutex_lock(&sim->coders[i].progress_lock);
		count = sim->coders[i].compile_count;
		pthread_mutex_unlock(&sim->coders[i].progress_lock);
		if (count < sim->args.number_of_compiles_required)
			return (0);
		i++;
	}
	return (1);
}

static void	wake_all_dongles(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->args.number_of_coders)
	{
		pthread_mutex_lock(&sim->dongles[i].lock);
		pthread_cond_broadcast(&sim->dongles[i].cond);
		pthread_mutex_unlock(&sim->dongles[i].lock);
		i++;
	}
}

void	*monitor_run(void *arg)
{
	t_sim	*sim;

	sim = (t_sim *)arg;
	while (!stop_check(&sim->stop))
	{
		if (check_burnout(sim) || check_all_done(sim))
		{
			stop_set(&sim->stop);
			wake_all_dongles(sim);
			break ;
		}
		sleep_ms(1);
	}
	return (NULL);
}
