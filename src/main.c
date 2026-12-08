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
