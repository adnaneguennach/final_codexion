#include "codexion.h"

void	set_state(t_coder *coder, int state)
{
	pthread_mutex_lock(&coder->mutex);
	coder->state = state;
	pthread_mutex_unlock(&coder->mutex);
}

void	set_last_compile(t_coder *coder, long ts)
{
	pthread_mutex_lock(&coder->mutex);
	coder->last_compile = ts;
	pthread_mutex_unlock(&coder->mutex);
}

int	get_running(t_sim *sim)
{
	int	r;

	pthread_mutex_lock(&sim->stop_mutex);
	r = sim->running;
	pthread_mutex_unlock(&sim->stop_mutex);
	return (r);
}

void	set_running(t_sim *sim, int val)
{
	pthread_mutex_lock(&sim->stop_mutex);
	sim->running = val;
	pthread_mutex_unlock(&sim->stop_mutex);
}

int	all_done(t_sim *sim)
{
	int	i;
	int	count;

	i = 0;
	while (i < sim->number_coders)
	{
		pthread_mutex_lock(&sim->coders[i].mutex);
		count = sim->coders[i].compiles;
		pthread_mutex_unlock(&sim->coders[i].mutex);
		if (count < sim->number_compiles)
			return (0);
		i++;
	}
	return (1);
}
