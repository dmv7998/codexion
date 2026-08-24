/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmavrovo <dmavrovo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/24 19:44:38 by dmavrovo          #+#    #+#             */
/*   Updated: 2026/08/24 19:44:51 by dmavrovo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SIMULATION_H
# define SIMULATION_H

# include <pthread.h>
# include "args.h"
# include "dongle.h"
# include "coder.h"
# include "logger.h"
# include "stop.h"

typedef struct s_sim
{
	t_args		args;
	t_dongle	*dongles;
	t_coder		*coders;
	pthread_t	*coder_threads;
	pthread_t	monitor_thread;
	t_logger	logger;
	t_stop		stop;
	long		start_time;
}	t_sim;

void	sim_run(t_sim *sim);
void	sim_destroy(t_sim *sim);

#endif