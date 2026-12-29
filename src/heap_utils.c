/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ipinto-m <ipinto-m@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 11:22:14 by ipinto-m          #+#    #+#             */
/*   Updated: 2026/12/29 11:56:42 by ipinto-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "heap.h"

bool	heap_node_before(t_heap_node a, t_heap_node b)
{
	if (a.priority_key != b.priority_key)
		return (a.priority_key < b.priority_key);
	else
		return (a.coder_id < b.coder_id);
}

void	heap_swap(t_heap_node *a, t_heap_node *b)
{
	t_heap_node	temp;

	temp = *a;
	*a = *b;
	*b = temp;
}

void	heap_sift_up(t_heap *heap, size_t idx)
{
	size_t	parent;

	while (idx > 0)
	{
		parent = (idx - 1) / 2;
		if (heap_node_before(heap->nodes[idx], heap->nodes[parent]))
		{
			heap_swap(&heap->nodes[idx], &heap->nodes[parent]);
			idx = parent;
		}
		else
			break ;
	}
}

void	heap_sift_down(t_heap *heap, size_t idx)
{
	size_t	best;
	size_t	left;
	size_t	right;

	while (true)
	{
		best = idx;
		left = 2 * idx + 1;
		right = 2 * idx + 2;
		if (left < heap->size
			&& heap_node_before(heap->nodes[left], heap->nodes[best]))
			best = left;
		if (right < heap->size
			&& heap_node_before(heap->nodes[right], heap->nodes[best]))
			best = right;
		if (best == idx)
			break ;
		heap_swap(&heap->nodes[idx], &heap->nodes[best]);
		idx = best;
	}
}
