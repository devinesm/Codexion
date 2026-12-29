/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ipinto-m <ipinto-m@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 21:14:30 by ipinto-m          #+#    #+#             */
/*   Updated: 2026/12/29 12:28:59 by ipinto-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "heap.h"

void	heap_destroy(t_heap *heap)
{
	if (heap == NULL)
		return ;
	free(heap->nodes);
	heap->nodes = NULL;
	heap->size = 0;
	heap->capacity = 0;
}

bool	heap_init(t_heap *heap, size_t capacity, t_scheduler sched)
{
	heap->nodes = NULL;
	heap->size = 0;
	heap->capacity = 0;
	heap->sched = sched;
	if (capacity == 0)
		return (false);
	heap->nodes = malloc(capacity * sizeof(t_heap_node));
	if (heap->nodes == NULL)
		return (false);
	heap->capacity = capacity;
	return (true);
}

bool	heap_push(t_heap *heap, t_heap_node node)
{
	if (heap->size >= heap->capacity)
		return (false);
	heap->nodes[heap->size] = node;
	heap_sift_up(heap, heap->size);
	heap->size = heap->size + 1;
	return (true);
}

bool	heap_pop(t_heap *heap, t_heap_node *out)
{
	if ((heap->size == 0) || (out == NULL))
		return (false);
	*out = heap->nodes[0];
	heap->size = heap->size - 1;
	if (heap->size > 0)
	{
		heap->nodes[0] = heap->nodes[heap->size];
		heap_sift_down(heap, 0);
	}
	return (true);
}
