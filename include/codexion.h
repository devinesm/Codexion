/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ipinto-m <ipinto-m@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:55:49 by ipinto-m         #+#    #+#             */
/*   Updated: 2026/12/08 14:55:49 by ipinto-m        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdbool.h>
# include <limits.h>
# include <stdio.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

# include "heap.h"

typedef struct s_sim	t_sim;

typedef struct s_config
{
	/* Read-only after initialization. */
	int			num_coders;
	/* Read-only after initialization. */
	long		time_to_burnout;
	/* Read-only after initialization. */
	long		time_to_compile;
	/* Read-only after initialization. */
	long		time_to_debug;
	/* Read-only after initialization. */
	long		time_to_refactor;
	/* Read-only after initialization. */
	int			comp_required;
	/* Read-only after initialization. */
	long		dongle_cooldown;
	/* Read-only after initialization. */
	t_scheduler	scheduler;
}	t_config;

typedef struct s_dongle
{
	/* Read-only after initialization. */
	int				id;
	/* Protected by mutex. */
	bool			is_taken;
	/* Protected by mutex. */
	long			cooldown_until;
	/* Protected by mutex. */
	t_heap			wait_queue;
	/* Lock primitive. */
	pthread_mutex_t	mutex;
	/* Condition variable for wait_queue. */
	pthread_cond_t	cond;
}	t_dongle;

typedef struct s_coder
{
	/* Read-only after initialization. */
	int				id;
	/* Read-only after pthread_create. */
	pthread_t		thread;
	/* Protected by coder_mutex. */
	long			last_compile_start;
	/* Protected by coder_mutex. */
	int				compile_count;
	/* Lock primitive. */
	pthread_mutex_t	coder_mutex;
	/* Read-only after initialization. */
	t_dongle		*left_dongle;
	/* Read-only after initialization. */
	t_dongle		*right_dongle;
	/* Read-only after initialization. */
	t_sim			*sim;
}	t_coder;

/*
** Lock ordering & state-before-log rules:
** 1. Never hold two dongle mutexes simultaneously, or lock the lower dongle
**    id before the higher one (TODO: decide strategy in Step 3.1).
** 2. Never acquire coder_mutex or a dongle mutex while holding state_mutex.
**    Acquiring state_mutex while holding coder_mutex is allowed.
** 3. Always update the relevant state (under coder_mutex for coder fields, or
**    under state_mutex for stop_flag) before acquiring state_mutex to log to
**    stdout, so the monitor never reads stale timestamps after a log.
*/
struct s_sim
{
	/* Read-only after initialization. */
	t_config		cfg;
	/* Read-only after initialization. */
	long			start_time;
	/* Protected by state_mutex. */
	bool			stop_flag;
	/* Protected by state_mutex. */
	long			arrival_counter;
	/* Protects stop_flag, arrival_counter, and stdout. */
	pthread_mutex_t	state_mutex;
	/* Read-only after pthread_create. */
	pthread_t		monitor_thread;
	/* Read-only after initialization. */
	t_coder			*coders;
	/* Read-only after initialization. */
	t_dongle		*dongles;
};

/* parsing.c */
int		parse_args(int argc, char **argv, t_config *cfg);

/* init.c */
int		sim_init(t_sim *sim);

/* cleanup.c */
void	destroy_dongles_range(t_dongle *dongles, int count);
void	destroy_coders_range(t_coder *coders, int count);
void	sim_cleanup(t_sim *sim);

/* time.c */
long	get_time_ms(void);
long	get_elapsed_ms(t_sim *sim);
void	sleep_ms(t_sim *sim, long duration_ms);

/* state.c */
bool	is_sim_stopped(t_sim *sim);
void	set_sim_stopped(t_sim *sim);

/* log.c */
void	log_status(t_sim *sim, int coder_id, const char *msg);
void	log_burnout(t_sim *sim, int coder_id);

#endif
