/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ipinto-m <ipinto-m@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 21:10:41 by ipinto-m          #+#    #+#             */
/*   Updated: 2026/12/08 22:24:07 by ipinto-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	init_fail(t_sim *sim, int stage, const char *msg)
{
	if (stage >= 3)
		destroy_dongles_range(sim->dongles, sim->cfg.num_coders);
	if (stage >= 2)
		pthread_mutex_destroy(&sim->state_mutex);
	if (stage >= 1)
	{
		free(sim->coders);
		free(sim->dongles);
		sim->coders = NULL;
		sim->dongles = NULL;
	}
	fprintf(stderr, "Error: init: %s\n", msg);
	return (-1);
}

static int	alloc_arrays(t_sim *sim)
{
	size_t	n;

	n = (size_t)sim->cfg.num_coders;
	sim->dongles = malloc(n * sizeof(t_dongle));
	if (sim->dongles == NULL)
		return (init_fail(sim, 0, "memory allocation failed"));
	memset(sim->dongles, 0, n * sizeof(t_dongle));
	sim->coders = malloc(n * sizeof(t_coder));
	if (sim->coders == NULL)
	{
		free(sim->dongles);
		sim->dongles = NULL;
		return (init_fail(sim, 0, "memory allocation failed"));
	}
	memset(sim->coders, 0, n * sizeof(t_coder));
	return (0);
}

static int	init_dongles(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->cfg.num_coders)
	{
		sim->dongles[i].id = i + 1;
		sim->dongles[i].is_taken = false;
		if (pthread_mutex_init(&sim->dongles[i].mutex, NULL) != 0)
		{
			destroy_dongles_range(sim->dongles, i);
			return (init_fail(sim, 2, "dongle mutex init failed"));
		}
		if (pthread_cond_init(&sim->dongles[i].cond, NULL) != 0)
		{
			pthread_mutex_destroy(&sim->dongles[i].mutex);
			destroy_dongles_range(sim->dongles, i);
			return (init_fail(sim, 2, "dongle cond init failed"));
		}
		i++;
	}
	return (0);
}

static int	init_coders(t_sim *sim)
{
	int	n;
	int	i;

	n = sim->cfg.num_coders;
	i = 0;
	while (i < n)
	{
		sim->coders[i].id = i + 1;
		sim->coders[i].compile_count = 0;
		sim->coders[i].last_compile_start = 0;
		sim->coders[i].left_dongle = &sim->dongles[i];
		sim->coders[i].right_dongle = &sim->dongles[(i + 1) % n];
		sim->coders[i].sim = sim;
		if (pthread_mutex_init(&sim->coders[i].coder_mutex, NULL) != 0)
		{
			destroy_coders_range(sim->coders, i);
			return (init_fail(sim, 3, "coder mutex init failed"));
		}
		i++;
	}
	return (0);
}

int	sim_init(t_sim *sim)
{
	sim->dongles = NULL;
	sim->coders = NULL;
	if (alloc_arrays(sim) < 0)
		return (-1);
	sim->stop_flag = 0;
	sim->arrival_counter = 0;
	if (pthread_mutex_init(&sim->state_mutex, NULL) != 0)
		return (init_fail(sim, 1, "state mutex init failed"));
	if (init_dongles(sim) < 0)
		return (-1);
	if (init_coders(sim) < 0)
		return (-1);
	return (0);
}
