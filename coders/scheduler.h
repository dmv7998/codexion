/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmavrovo <dmavrovo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/24 19:41:24 by dmavrovo          #+#    #+#             */
/*   Updated: 2026/08/24 19:41:40 by dmavrovo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SCHEDULER_H
# define SCHEDULER_H

# define SCHEDULER_FIFO 0
# define SCHEDULER_EDF 1

typedef struct s_request
{
	int		coder_id;
	long	priority;
	int		used;
}	t_request;

typedef struct s_pqueue
{
	t_request	slots[2];
}	t_pqueue;

void	pqueue_init(t_pqueue *pq);
void	pqueue_push(t_pqueue *pq, int coder_id, long priority);
void	pqueue_remove(t_pqueue *pq, int coder_id);
int		pqueue_pop_min(t_pqueue *pq);
int		pqueue_peek_min(t_pqueue *pq);

#endif