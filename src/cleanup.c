/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ipinto-m <ipinto-m@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 21:10:47 by ipinto-m          #+#    #+#             */
/*   Updated: 2026/12/08 22:13:38 by ipinto-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	destroy_dongles_range(t_dongle *dongles, int count)
{
	int	i;

	if (dongles == NULL)
		return ;
	i = count - 1;
	while (i >= 0)
	{
		heap_destroy(&dongles[i].wait_queue);
		pthread_cond_destroy(&dongles[i].cond);
		pthread_mutex_destroy(&dongles[i].mutex);
		i--;
	}
}

void	destroy_coders_range(t_coder *coders, int count)
{
	int	i;

	if (coders == NULL)
		return ;
	i = count - 1;
	while (i >= 0)
	{
		pthread_mutex_destroy(&coders[i].coder_mutex);
		i--;
	}
}

void	sim_cleanup(t_sim *sim)
{
	if (sim == NULL)
		return ;
	if (sim->coders != NULL)
	{
		destroy_coders_range(sim->coders, sim->cfg.num_coders);
		free(sim->coders);
		sim->coders = NULL;
	}
	if (sim->dongles != NULL)
	{
		destroy_dongles_range(sim->dongles, sim->cfg.num_coders);
		free(sim->dongles);
		sim->dongles = NULL;
	}
	pthread_mutex_destroy(&sim->state_mutex);
}
