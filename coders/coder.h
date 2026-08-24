/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmavrovo <dmavrovo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/24 19:26:45 by dmavrovo          #+#    #+#             */
/*   Updated: 2026/08/24 19:26:53 by dmavrovo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODER_H
# define CODER_H

# include <pthread.h>
# include "dongle.h"
# include "args.h"
# include "logger.h"
# include "stop.h"

typedef struct s_coder
{
	int				id;
	t_dongle		*left;
	t_dongle		*right;
	long			last_compile_start;
	int				compile_count;
	t_args			*args;
	t_logger		*logger;
	t_stop			*stop;
	long			start_time;
	pthread_mutex_t	progress_lock;
}	t_coder;

void	coder_init(t_coder *c, t_dongle *left, t_dongle *right, t_args *args);
void	*coder_run(void *arg);

#endif