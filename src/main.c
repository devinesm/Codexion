/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ipinto-m <ipinto-m@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:55:49 by ipinto-m         #+#    #+#             */
/*   Updated: 2026/12/08 14:55:49 by ipinto-m        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** TODO: before creating the first thread, set sim->start_time.
** TODO: if any pthread_create fails midway, call set_sim_stopped(&sim)
** before calling pthread_join on the already created threads.
*/

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_sim	sim;

	if (parse_args(argc, argv, &sim.cfg) < 0)
		return (1);
	if (sim_init(&sim) < 0)
		return (1);
	sim_cleanup(&sim);
	return (0);
}
