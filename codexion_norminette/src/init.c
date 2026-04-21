#include "codexion.h"

static int	parse_times(t_sim *sim, char **argv)
{
	sim->burnout_time = ft_atol(argv[2]);
	sim->compile_time = ft_atol(argv[3]);
	sim->debug_time = ft_atol(argv[4]);
	sim->refactor_time = ft_atol(argv[5]);
	sim->dongle_cooldown = ft_atol(argv[7]);
	if (sim->burnout_time == -1 || sim->compile_time == -1
		|| sim->debug_time == -1 || sim->refactor_time == -1
		|| sim->dongle_cooldown == -1)
		return (0);
	return (1);
}

int	parse_args(t_sim *sim, int argc, char **argv)
{
	if (argc != 9)
		return (0);
	sim->number_coders = ft_atol(argv[1]);
	if (sim->number_coders <= 0)
		return (0);
	if (!parse_times(sim, argv))
		return (0);
	sim->number_compiles = ft_atol(argv[6]);
	if (sim->number_compiles <= 0)
		return (0);
	if (strcmp(argv[8], "fifo") == 0)
		sim->scheduler = 0;
	else if (strcmp(argv[8], "edf") == 0)
		sim->scheduler = 1;
	else
		return (0);
	return (1);
}

static int	init_coders_and_dongles(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->number_coders)
	{
		sim->coders[i].id = i + 1;
		sim->coders[i].compiles = 0;
		sim->coders[i].last_compile = 0;
		sim->coders[i].my_turn = 0;
		sim->coders[i].state = 0;
		sim->coders[i].left_dongle = i;
		sim->coders[i].right_dongle = (i + 1) % sim->number_coders;
		pthread_mutex_init(&sim->coders[i].mutex, NULL);
		sim->dongles[i].cooldown = 0;
		sim->dongles[i].held_by = -1;
		sim->dongles[i].queue_size = 0;
		sim->dongles[i].queue = malloc(sizeof(t_waiter) * sim->number_coders);
		if (!sim->dongles[i].queue)
			return (0);
		pthread_cond_init(&sim->dongles[i].cond, NULL);
		pthread_mutex_init(&sim->dongles[i].mutex, NULL);
		i++;
	}
	return (1);
}

int	init_sim(t_sim *sim)
{
	int	i;

	sim->coders = malloc(sizeof(t_coder) * sim->number_coders);
	sim->dongles = malloc(sizeof(t_dongle) * sim->number_coders);
	if (!sim->coders || !sim->dongles)
		return (0);
	if (!init_coders_and_dongles(sim))
		return (0);
	pthread_mutex_init(&sim->mutex, NULL);
	pthread_mutex_init(&sim->stop_mutex, NULL);
	sim->start_time = get_time_ms();
	sim->running = 1;
	sim->burnout = 0;
	sim->burned_out = 0;
	i = 0;
	while (i < sim->number_coders)
	{
		sim->coders[i].last_compile = sim->start_time;
		i++;
	}
	return (1);
}
