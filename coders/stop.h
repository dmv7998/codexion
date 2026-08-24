/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stop.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmavrovo <dmavrovo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/24 19:45:47 by dmavrovo          #+#    #+#             */
/*   Updated: 2026/08/24 19:45:58 by dmavrovo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STOP_H
# define STOP_H

# include <pthread.h>

typedef struct s_stop
{
	pthread_mutex_t	lock;
	int				flag;
}	t_stop;

int		stop_init(t_stop *s);
void	stop_destroy(t_stop *s);
void	stop_set(t_stop *s);
int		stop_check(t_stop *s);

#endif