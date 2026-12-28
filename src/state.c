/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   state.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ipinto-m <ipinto-m@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 16:28:35 by ipinto-m          #+#    #+#             */
/*   Updated: 2026/12/28 16:39:35 by ipinto-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

bool	is_sim_stopped(t_sim *sim)
{
	bool	stopped;

	pthread_mutex_lock(&sim->state_mutex);
	stopped = sim->stop_flag;
	pthread_mutex_unlock(&sim->state_mutex);
	return (stopped);
}

void	set_sim_stopped(t_sim *sim)
{
	pthread_mutex_lock(&sim->state_mutex);
	sim->stop_flag = true;
	pthread_mutex_unlock(&sim->state_mutex);
}
