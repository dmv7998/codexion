/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmavrovo <dmavrovo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/24 19:46:08 by dmavrovo          #+#    #+#             */
/*   Updated: 2026/08/24 19:46:20 by dmavrovo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTILS_H
# define UTILS_H

# ifndef _DEFAULT_SOURCE
#  define _DEFAULT_SOURCE
# endif

# include <sys/time.h>
# include <time.h>
# include <unistd.h>

long	get_time_ms(void);
void	sleep_ms(long ms);
void	ms_to_timespec(long ms, struct timespec *ts);

#endif