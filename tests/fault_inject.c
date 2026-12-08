/*
** Test helper for codexion, NOT part of the project build.
**
** Built as a shared library and loaded with LD_PRELOAD, it sits in front of
** pthread_mutex_init / pthread_cond_init (and their destroy functions) to:
**   1. make the Nth call of one function fail on purpose:
**        FAIL_FUNC=pthread_mutex_init FAIL_AT=3 ./codexion ...
**   2. count successful inits and destroys, and write the totals to the file
**      named by FAULT_REPORT when the program exits normally (only from a
**      process that made at least one of these calls).
**
** Init/destroy calls happen in the main thread only (before the threads are
** created and after they are joined), so plain counters are enough here.
*/
#define _GNU_SOURCE
#include <dlfcn.h>
#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int	g_mutex_calls;
static int	g_mutex_inits;
static int	g_mutex_destroys;
static int	g_cond_calls;
static int	g_cond_inits;
static int	g_cond_destroys;

static int	should_fail(const char *name, int call_number)
{
	const char	*func = getenv("FAIL_FUNC");
	const char	*at = getenv("FAIL_AT");

	return (func != NULL && at != NULL && strcmp(func, name) == 0
		&& atoi(at) == call_number);
}

int	pthread_mutex_init(pthread_mutex_t *m, const pthread_mutexattr_t *a)
{
	static int	(*real)(pthread_mutex_t *, const pthread_mutexattr_t *);
	int			ret;

	if (real == NULL)
		real = dlsym(RTLD_NEXT, "pthread_mutex_init");
	g_mutex_calls++;
	if (should_fail("pthread_mutex_init", g_mutex_calls))
		return (EAGAIN);
	ret = real(m, a);
	if (ret == 0)
		g_mutex_inits++;
	return (ret);
}

int	pthread_mutex_destroy(pthread_mutex_t *m)
{
	static int	(*real)(pthread_mutex_t *);

	if (real == NULL)
		real = dlsym(RTLD_NEXT, "pthread_mutex_destroy");
	g_mutex_destroys++;
	return (real(m));
}

int	pthread_cond_init(pthread_cond_t *c, const pthread_condattr_t *a)
{
	static int	(*real)(pthread_cond_t *, const pthread_condattr_t *);
	int			ret;

	if (real == NULL)
		real = dlsym(RTLD_NEXT, "pthread_cond_init");
	g_cond_calls++;
	if (should_fail("pthread_cond_init", g_cond_calls))
		return (EAGAIN);
	ret = real(c, a);
	if (ret == 0)
		g_cond_inits++;
	return (ret);
}

int	pthread_cond_destroy(pthread_cond_t *c)
{
	static int	(*real)(pthread_cond_t *);

	if (real == NULL)
		real = dlsym(RTLD_NEXT, "pthread_cond_destroy");
	g_cond_destroys++;
	return (real(c));
}

__attribute__((destructor))
static void	write_report(void)
{
	const char	*path = getenv("FAULT_REPORT");
	FILE		*f;

	if (path == NULL || g_mutex_calls + g_cond_calls
		+ g_mutex_destroys + g_cond_destroys == 0)
		return ;
	f = fopen(path, "w");
	if (f == NULL)
		return ;
	fprintf(f, "%d %d %d %d %d %d\n", g_mutex_calls, g_mutex_inits,
		g_mutex_destroys, g_cond_calls, g_cond_inits, g_cond_destroys);
	fclose(f);
}
