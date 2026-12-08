/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ipinto-m <ipinto-m@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 16:03:59 by ipinto-m          #+#    #+#             */
/*   Updated: 2026/12/08 16:44:56 by ipinto-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	print_val_error(const char *name, const char *val, const char *msg)
{
	if (val != NULL)
		fprintf(stderr, "Error: %s: '%s' %s\n", name, val, msg);
	else
		fprintf(stderr, "Error: %s: %s\n", name, msg);
	return (-1);
}

static int	parse_uint_arg(const char *str, const char *name, int min, int *out)
{
	int		i;
	long	res;

	if (str == NULL || str[0] == '\0')
		return (print_val_error(name, str, "is not a positive integer"));
	i = 0;
	res = 0;
	while (str[i] != '\0')
	{
		if (str[i] < '0' || str[i] > '9')
			return (print_val_error(name, str, "is not a positive integer"));
		res = res * 10 + (str[i] - '0');
		if (res > INT_MAX)
			return (print_val_error(name, str, "exceeds INT_MAX"));
		i++;
	}
	if (res < min)
	{
		fprintf(stderr, "Error: %s: must be at least %d\n", name, min);
		return (-1);
	}
	*out = (int)res;
	return (0);
}

static int	parse_scheduler(const char *str, t_scheduler *out_sched)
{
	if (str != NULL && strcmp(str, "fifo") == 0)
	{
		*out_sched = CODEX_FIFO;
		return (0);
	}
	if (str != NULL && strcmp(str, "edf") == 0)
	{
		*out_sched = CODEX_EDF;
		return (0);
	}
	return (print_val_error("scheduler", str, "must be 'fifo' or 'edf'"));
}

static void	fill_config(t_config *cfg, const int *vals, t_scheduler sched)
{
	cfg->num_coders = vals[0];
	cfg->time_to_burnout = (long)vals[1];
	cfg->time_to_compile = (long)vals[2];
	cfg->time_to_debug = (long)vals[3];
	cfg->time_to_refactor = (long)vals[4];
	cfg->comp_required = vals[5];
	cfg->dongle_cooldown = (long)vals[6];
	cfg->scheduler = sched;
}

int	parse_args(int argc, char **argv, t_config *cfg)
{
	int			v[7];
	t_scheduler	sched;

	if (argc != 9)
		return (print_val_error("arguments", NULL, "expected 8 arguments"));
	if (parse_uint_arg(argv[1], "number_of_coders", 1, &v[0]) < 0)
		return (-1);
	if (parse_uint_arg(argv[2], "time_to_burnout", 1, &v[1]) < 0)
		return (-1);
	if (parse_uint_arg(argv[3], "time_to_compile", 0, &v[2]) < 0)
		return (-1);
	if (parse_uint_arg(argv[4], "time_to_debug", 0, &v[3]) < 0)
		return (-1);
	if (parse_uint_arg(argv[5], "time_to_refactor", 0, &v[4]) < 0)
		return (-1);
	if (parse_uint_arg(argv[6], "number_of_compiles_required", 1, &v[5]) < 0)
		return (-1);
	if (parse_uint_arg(argv[7], "dongle_cooldown", 0, &v[6]) < 0)
		return (-1);
	if (parse_scheduler(argv[8], &sched) < 0)
		return (-1);
	fill_config(cfg, v, sched);
	return (0);
}
