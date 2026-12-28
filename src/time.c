/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ipinto-m <ipinto-m@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 15:59:45 by ipinto-m          #+#    #+#             */
/*   Updated: 2026/12/28 16:50:29 by ipinto-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((long)tv.tv_sec * 1000 + (long)tv.tv_usec / 1000);
}

long	get_elapsed_ms(t_sim *sim)
{
	return (get_time_ms() - sim->start_time);
}

void	sleep_ms(t_sim *sim, long duration_ms)
{
	long	end_time;

	end_time = get_elapsed_ms(sim) + duration_ms;
	while (get_elapsed_ms(sim) < end_time && !is_sim_stopped(sim))
		usleep(500);
}
