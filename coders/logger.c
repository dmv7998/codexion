/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logger.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmavrovo <dmavrovo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/24 19:37:09 by dmavrovo          #+#    #+#             */
/*   Updated: 2026/08/24 19:37:15 by dmavrovo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "logger.h"
#include <stdio.h>

int	logger_init(t_logger *logger)
{
	return (pthread_mutex_init(&logger->lock, NULL));
}

void	logger_destroy(t_logger *logger)
{
	pthread_mutex_destroy(&logger->lock);
}

void	log_event(t_logger *logger, long timestamp, int id, const char *action)
{
	pthread_mutex_lock(&logger->lock);
	printf("%ld %d %s\n", timestamp, id, action);
	pthread_mutex_unlock(&logger->lock);
}
