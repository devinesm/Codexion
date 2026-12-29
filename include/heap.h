/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ipinto-m <ipinto-m@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:55:49 by ipinto-m         #+#    #+#             */
/*   Updated: 2026/12/08 14:55:49 by ipinto-m        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HEAP_H
# define HEAP_H

# include <stddef.h>
# include <stdlib.h>
# include <stdbool.h>

typedef enum e_scheduler
{
	CODEX_FIFO,
	CODEX_EDF
}	t_scheduler;

typedef struct s_heap_node
{
	/* Protected by the owning dongle's mutex. */
	int			coder_id;
	/* Protected by the owning dongle's mutex. */
	long		priority_key;
}	t_heap_node;

/*
** The heap has no internal lock. All heap operations must hold the owning
** dongle's mutex.
*/
typedef struct s_heap
{
	/* Protected by the owning dongle's mutex. */
	t_heap_node	*nodes;
	/* Protected by the owning dongle's mutex. */
	size_t		size;
	/* Read-only after initialization; always <= 2. */
	size_t		capacity;
	/* Read-only after initialization. */
	t_scheduler	sched;
}	t_heap;

/* heap.c */
void	heap_destroy(t_heap *heap);
bool	heap_init(t_heap *heap, size_t capacity, t_scheduler sched);
bool	heap_push(t_heap *heap, t_heap_node node);
bool	heap_pop(t_heap *heap, t_heap_node *out);

/* heap_utils.c */
bool	heap_node_before(t_heap_node a, t_heap_node b);
void	heap_swap(t_heap_node *a, t_heap_node *b);
void	heap_sift_up(t_heap *heap, size_t idx);
void	heap_sift_down(t_heap *heap, size_t idx);

#endif
