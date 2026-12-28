/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ipinto-m <ipinto-m@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 17:18:05 by ipinto-m          #+#    #+#             */
/*   Updated: 2026/12/28 17:30:55 by ipinto-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	append_long(char *buf, int pos, long n)
{
	if (n >= 10)
		pos = append_long(buf, pos, n / 10);
	buf[pos++] = (n % 10) + '0';
	return (pos);
}

static int	append_str(char *buf, int pos, const char *str)
{
	int	i;

	i = 0;
	while (str[i])
		buf[pos++] = str[i++];
	return (pos);
}

static void	write_log(t_sim *sim, int coder_id, const char *msg)
{
	char	buf[128];
	int		pos;
	long	timestamp;

	timestamp = get_elapsed_ms(sim);
	pos = 0;
	pos = append_long(buf, pos, timestamp);
	buf[pos++] = ' ';
	pos = append_long(buf, pos, (long)coder_id);
	buf[pos++] = ' ';
	pos = append_str(buf, pos, msg);
	buf[pos++] = '\n';
	write(1, buf, pos);
}

void	log_status(t_sim *sim, int coder_id, const char *msg)
{
	pthread_mutex_lock(&sim->state_mutex);
	if (!sim->stop_flag)
		write_log(sim, coder_id, msg);
	pthread_mutex_unlock(&sim->state_mutex);
}

void	log_burnout(t_sim *sim, int coder_id)
{
	pthread_mutex_lock(&sim->state_mutex);
	if (!sim->stop_flag)
	{
		sim->stop_flag = true;
		write_log(sim, coder_id, "burned out");
	}
	pthread_mutex_unlock(&sim->state_mutex);
}
