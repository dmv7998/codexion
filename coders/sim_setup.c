/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sim_setup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmavrovo <dmavrovo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/24 19:42:10 by dmavrovo          #+#    #+#             */
/*   Updated: 2026/08/24 19:42:22 by dmavrovo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "sim_setup.h"
#include <stdlib.h>

static int	sim_alloc(t_sim *sim)
{
	int	n;

	n = sim->args.number_of_coders;
	sim->dongles = malloc(sizeof(t_dongle) * n);
	sim->coders = malloc(sizeof(t_coder) * n);
	sim->coder_threads = malloc(sizeof(pthread_t) * n);
	if (!sim->dongles || !sim->coders || !sim->coder_threads)
	{
		free(sim->dongles);
		free(sim->coders);
		free(sim->coder_threads);
		return (-1);
	}
	return (0);
}

static void	init_dongles(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->args.number_of_coders)
	{
		dongle_init(&sim->dongles[i], sim->args.dongle_cooldown,
			sim->args.scheduler);
		i++;
	}
}

static void	init_coders(t_sim *sim)
{
	int	i;
	int	n;

	n = sim->args.number_of_coders;
	i = 0;
	while (i < n)
	{
		coder_init(&sim->coders[i], &sim->dongles[i],
			&sim->dongles[(i - 1 + n) % n], &sim->args);
		sim->coders[i].id = i + 1;
		sim->coders[i].logger = &sim->logger;
		sim->coders[i].stop = &sim->stop;
		i++;
	}
}

int	sim_init(t_sim *sim, t_args *args)
{
	sim->args = *args;
	if (sim_alloc(sim) != 0)
		return (-1);
	if (logger_init(&sim->logger) != 0)
	{
		free(sim->dongles);
		free(sim->coders);
		free(sim->coder_threads);
		return (-1);
	}
	if (stop_init(&sim->stop) != 0)
	{
		logger_destroy(&sim->logger);
		free(sim->dongles);
		free(sim->coders);
		free(sim->coder_threads);
		return (-1);
	}
	init_dongles(sim);
	init_coders(sim);
	return (0);
}
