/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmavrovo <dmavrovo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/24 19:44:03 by dmavrovo          #+#    #+#             */
/*   Updated: 2026/08/24 19:44:19 by dmavrovo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "simulation.h"
#include "monitor.h"
#include "utils.h"
#include <stdlib.h>

static void	set_start_times(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->args.number_of_coders)
	{
		sim->coders[i].start_time = sim->start_time;
		sim->coders[i].last_compile_start = sim->start_time;
		i++;
	}
}

void	sim_run(t_sim *sim)
{
	int	i;

	sim->start_time = get_time_ms();
	set_start_times(sim);
	pthread_create(&sim->monitor_thread, NULL, monitor_run, sim);
	i = 0;
	while (i < sim->args.number_of_coders)
	{
		pthread_create(&sim->coder_threads[i], NULL, coder_run,
			&sim->coders[i]);
		i++;
	}
	i = 0;
	while (i < sim->args.number_of_coders)
		pthread_join(sim->coder_threads[i++], NULL);
	pthread_join(sim->monitor_thread, NULL);
}

void	sim_destroy(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->args.number_of_coders)
	{
		dongle_destroy(&sim->dongles[i]);
		pthread_mutex_destroy(&sim->coders[i].progress_lock);
		i++;
	}
	logger_destroy(&sim->logger);
	stop_destroy(&sim->stop);
	free(sim->dongles);
	free(sim->coders);
	free(sim->coder_threads);
}
