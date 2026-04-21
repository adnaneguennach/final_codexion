#ifndef CODEXION_H
# define CODEXION_H

# include <unistd.h>
# include <sys/time.h>
# include <pthread.h>
# include <string.h>
# include <stdio.h>
# include <stdlib.h>

typedef struct s_waiter
{
	int		coder_id;
	long	timestamp;
}	t_waiter;

typedef struct s_dongle
{
	long			cooldown;
	int				held_by;
	t_waiter		*queue;
	int				queue_size;
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
}	t_dongle;

typedef struct s_coder
{
	int				id;
	int				compiles;
	long			last_compile;
	pthread_mutex_t	mutex;
	int				left_dongle;
	int				right_dongle;
	int				my_turn;
	int				state;
}	t_coder;

typedef struct s_sim
{
	int				number_coders;
	long			burnout_time;
	long			debug_time;
	long			compile_time;
	long			refactor_time;
	int				number_compiles;
	long			dongle_cooldown;
	t_dongle		*dongles;
	t_coder			*coders;
	int				scheduler;
	pthread_mutex_t	mutex;
	pthread_mutex_t	stop_mutex;
	long			start_time;
	int				running;
	int				burnout;
	int				burned_out;
}	t_sim;

typedef struct s_thread_arg
{
	t_coder	*coder;
	t_sim	*sim;
}	t_thread_arg;

/* heap.c */
void		ft_swap(t_waiter *a, t_waiter *b);
void		heap_push(t_waiter *queue, int *size, t_waiter new_entry);
t_waiter	heap_pop(t_waiter *queue, int *size);

/* utils.c */
int			is_valid_int(char *str);
long		ft_atol(char *str);
long		get_time_ms(void);
void		precise_usleep(long usec, t_sim *sim);
void		log_action(t_sim *sim, int coder_id, char *action);

/* state.c */
void		set_state(t_coder *coder, int state);
void		set_last_compile(t_coder *coder, long ts);
int			get_running(t_sim *sim);
void		set_running(t_sim *sim, int val);
int			all_done(t_sim *sim);

/* init.c */
int			parse_args(t_sim *sim, int argc, char **argv);
int			init_sim(t_sim *sim);

/* dongle.c */
void		grab_dongle(t_sim *sim, t_coder *coder, int dongle_index);
void		release_dongle(t_sim *sim, int dongle_index);

/* routine.c */
void		*coder_routine(void *arg);
void		*monitor_routine(void *arg);

#endif
