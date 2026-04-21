#include "codexion.h"

static int	grab_both_dongles(t_sim *sim, t_coder *coder)
{
	int	first;
	int	second;

	set_state(coder, 0);
	pthread_mutex_lock(&coder->mutex);
	coder->my_turn = 0;
	pthread_mutex_unlock(&coder->mutex);
	if (coder->id % 2 == 0)
	{
		first = coder->left_dongle;
		second = coder->right_dongle;
	}
	else
	{
		first = coder->right_dongle;
		second = coder->left_dongle;
	}
	grab_dongle(sim, coder, first);
	if (coder->my_turn == -1)
		return (0);
	if (sim->number_coders > 1)
	{
		grab_dongle(sim, coder, second);
		if (coder->my_turn == -1)
		{
			release_dongle(sim, first);
			return (0);
		}
	}
	return (1);
}

static void	perform_tasks(t_sim *sim, t_coder *coder, int *compiles)
{
	set_last_compile(coder, get_time_ms());
	set_state(coder, 1);
	log_action(sim, coder->id, "is compiling");
	precise_usleep(sim->compile_time * 1000, sim);
	release_dongle(sim, coder->left_dongle);
	if (sim->number_coders > 1)
		release_dongle(sim, coder->right_dongle);
	pthread_mutex_lock(&coder->mutex);
	coder->compiles++;
	*compiles = coder->compiles;
	pthread_mutex_unlock(&coder->mutex);
	set_state(coder, 2);
	log_action(sim, coder->id, "is debugging");
	precise_usleep(sim->debug_time * 1000, sim);
	set_state(coder, 3);
	log_action(sim, coder->id, "is refactoring");
	precise_usleep(sim->refactor_time * 1000, sim);
}

void	*coder_routine(void *arg)
{
	t_coder			*coder;
	t_sim			*sim;
	t_thread_arg	*data;
	int				compiles;

	data = (t_thread_arg *)arg;
	coder = data->coder;
	sim = data->sim;
	if (coder->id % 2 == 0)
		usleep(2000);
	while (get_running(sim))
	{
		if (!grab_both_dongles(sim, coder))
			return (NULL);
		if (!get_running(sim))
			return (NULL);
		perform_tasks(sim, coder, &compiles);
		if (compiles >= sim->number_compiles)
		{
			if (all_done(sim))
				set_running(sim, 0);
			return (NULL);
		}
	}
	return (NULL);
}

static void	handle_burnout(t_sim *sim, int i)
{
	int	j;

	log_action(sim, sim->coders[i].id, "burned out");
	pthread_mutex_lock(&sim->stop_mutex);
	sim->burned_out = 1;
	sim->running = 0;
	pthread_mutex_unlock(&sim->stop_mutex);
	j = 0;
	while (j < sim->number_coders)
	{	
		pthread_mutex_lock(&sim->dongles[j].mutex);
		pthread_cond_broadcast(&sim->dongles[j].cond);
		pthread_mutex_unlock(&sim->dongles[j].mutex);
		j++;
	}
}

void	*monitor_routine(void *arg)
{
	t_sim	*sim;
	int		i;
	int		st;
	long	lc;

	sim = (t_sim *)arg;
	while (get_running(sim))
	{
		i = 0;
		while (i < sim->number_coders)
		{
			pthread_mutex_lock(&sim->coders[i].mutex);
			st = sim->coders[i].state;
			lc = sim->coders[i].last_compile;
			pthread_mutex_unlock(&sim->coders[i].mutex);
			if (st == 0 && (get_time_ms() - lc >= sim->burnout_time))
			{
				handle_burnout(sim, i);
				return (NULL);
			}
			i++;
		}
		usleep(500);
	}
	return (NULL);
}
