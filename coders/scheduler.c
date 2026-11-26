/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmavrovo <dmavrovo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/24 19:40:49 by dmavrovo          #+#    #+#             */
/*   Updated: 2026/08/25 13:40:57 by dmavrovo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "scheduler.h"

void	pqueue_init(t_pqueue *pq)
{
	pq->slots[0].used = 0;
	pq->slots[1].used = 0;
}

void	pqueue_push(t_pqueue *pq, int coder_id, long priority)
{
	if (!pq->slots[0].used)
	{
		pq->slots[0].coder_id = coder_id;
		pq->slots[0].priority = priority;
		pq->slots[0].used = 1;
	}
	else if (!pq->slots[1].used)
	{
		pq->slots[1].coder_id = coder_id;
		pq->slots[1].priority = priority;
		pq->slots[1].used = 1;
	}
}

void	pqueue_remove(t_pqueue *pq, int coder_id)
{
	if (pq->slots[0].used && pq->slots[0].coder_id == coder_id)
		pq->slots[0].used = 0;
	else if (pq->slots[1].used && pq->slots[1].coder_id == coder_id)
		pq->slots[1].used = 0;
}

int	pqueue_pop_min(t_pqueue *pq)
{
	int	winner;

	if (!pq->slots[0].used)
		winner = 1;
	else if (!pq->slots[1].used)
		winner = 0;
	else if (pq->slots[0].priority < pq->slots[1].priority)
		winner = 0;
	else if (pq->slots[1].priority < pq->slots[0].priority)
		winner = 1;
	else if (pq->slots[0].coder_id > pq->slots[1].coder_id)
		winner = 0;
	else
		winner = 1;
	pq->slots[winner].used = 0;
	return (pq->slots[winner].coder_id);
}

int	pqueue_peek_min(t_pqueue *pq)
{
	if (!pq->slots[0].used && !pq->slots[1].used)
		return (-1);
	if (!pq->slots[0].used)
		return (pq->slots[1].coder_id);
	if (!pq->slots[1].used)
		return (pq->slots[0].coder_id);
	if (pq->slots[0].priority < pq->slots[1].priority)
		return (pq->slots[0].coder_id);
	if (pq->slots[1].priority < pq->slots[0].priority)
		return (pq->slots[1].coder_id);
	if (pq->slots[0].coder_id > pq->slots[1].coder_id)
		return (pq->slots[0].coder_id);
	return (pq->slots[1].coder_id);
}
