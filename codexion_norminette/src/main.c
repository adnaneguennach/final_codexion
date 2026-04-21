#include "codexion.h"

static void	cleanup(t_sim *sim, t_thread_arg *args, pthread_t *threads)
{
	int	i;

	i = 0;
	while (i < sim->number_coders)
	{
		pthread_mutex_destroy(&sim->dongles[i].mutex);
		pthread_cond_destroy(&sim->dongles[i].cond);
		pthread_mutex_destroy(&sim->coders[i].mutex);
		free(sim->dongles[i].queue);
		i++;
	}
	pthread_mutex_destroy(&sim->mutex);
	pthread_mutex_destroy(&sim->stop_mutex);
	free(sim->coders);
	free(sim->dongles);
	free(args);
	free(threads);
}

static int	start_threads(t_sim *sim, pthread_t *t, t_thread_arg *a)
{
	pthread_t	monitor;
	int			i;

	i = 0;
	pthread_create(&monitor, NULL, monitor_routine, sim);
	while (i < sim->number_coders)
	{
		a[i].coder = &sim->coders[i];
		a[i].sim = sim;
		pthread_create(&t[i], NULL, coder_routine, &a[i]);
		i++;
	}
	i = 0;
	while (i < sim->number_coders)
	{
		pthread_join(t[i], NULL);
		i++;
	}
	pthread_join(monitor, NULL);
	return (1);
}

int	main(int argc, char **argv)
{
	t_sim			sim;
	pthread_t		*threads;
	t_thread_arg	*args;

	if (!parse_args(&sim, argc, argv))
	{
		write(2, "PARSING ERROR\n", 14);
		return (1);
	}
	if (!init_sim(&sim))
	{
		write(2, "INIT ERROR\n", 11);
		return (1);
	}
	args = malloc(sizeof(t_thread_arg) * sim.number_coders);
	threads = malloc(sizeof(pthread_t) * sim.number_coders);
	if (!args || !threads)
	{
		write(2, "MALLOC ERROR\n", 13);
		return (1);
	}
	start_threads(&sim, threads, args);
	cleanup(&sim, args, threads);
	return (0);
}
