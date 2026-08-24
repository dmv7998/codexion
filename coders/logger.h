/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logger.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmavrovo <dmavrovo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/24 19:37:39 by dmavrovo          #+#    #+#             */
/*   Updated: 2026/08/24 19:37:42 by dmavrovo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LOGGER_H
# define LOGGER_H

# include <pthread.h>

typedef struct s_logger
{
	pthread_mutex_t	lock;
}	t_logger;

int		logger_init(t_logger *logger);
void	logger_destroy(t_logger *logger);
void	log_event(t_logger *logger, long timestamp, int id, const char *action);

#endif