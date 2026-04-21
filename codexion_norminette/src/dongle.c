#include "codexion.h"

static void	enqueue_waiter(t_sim *sim, t_coder *coder, t_dongle *dongle)
{
	t_waiter	waiter;
	long		deadline;

	waiter.coder_id = coder->id;
	if (sim->scheduler == 0)
		waiter.timestamp = get_time_ms();
	else
	{
		pthread_mutex_lock(&coder->mutex);
		deadline = coder->last_compile + sim->burnout_time;
		pthread_mutex_unlock(&coder->mutex);
		waiter.timestamp = deadline;
	}
	heap_push(dongle->queue, &dongle->queue_size, waiter);
	if (dongle->queue_size == 1 && dongle->held_by == -1
		&& get_time_ms() >= dongle->cooldown)
		coder->my_turn = 1;
}

static void	wait_for_turn(t_sim *sim, t_coder *coder, t_dongle *dongle)
{
	struct timespec	ts;
	long			now;

	while (coder->my_turn == 0)
	{
		if (!get_running(sim))
		{
			heap_pop(dongle->queue, &dongle->queue_size);
			coder->my_turn = -1;
			return ;
		}
		if (dongle->held_by == -1 && dongle->queue_size > 0
			&& dongle->queue[0].coder_id == coder->id)
		{
			coder->my_turn = 1;
			break ;
		}
		now = get_time_ms();
		if (dongle->cooldown > now)
		{
			ts.tv_sec = dongle->cooldown / 1000;
			ts.tv_nsec = (dongle->cooldown % 1000) * 1000000;
			pthread_cond_timedwait(&dongle->cond, &dongle->mutex, &ts);
		}
		else
			pthread_cond_wait(&dongle->cond, &dongle->mutex);
	}
}

void	grab_dongle(t_sim *sim, t_coder *coder, int dongle_index)
{
	t_dongle	*dongle;

	dongle = &sim->dongles[dongle_index];
	pthread_mutex_lock(&dongle->mutex);
	enqueue_waiter(sim, coder, dongle);
	wait_for_turn(sim, coder, dongle);
	if (coder->my_turn == -1)
	{
		pthread_mutex_unlock(&dongle->mutex);
		return ;
	}
	coder->my_turn = 0;
	dongle->held_by = coder->id;
	pthread_mutex_unlock(&dongle->mutex);
	if (!get_running(sim))
	{
		coder->my_turn = -1;
		return ;
	}
	log_action(sim, coder->id, "has taken a dongle");
}

void	release_dongle(t_sim *sim, int dongle_index)
{
	t_dongle	*dongle;

	dongle = &sim->dongles[dongle_index];
	pthread_mutex_lock(&dongle->mutex);
	dongle->held_by = -1;
	if (dongle->queue_size == 0)
	{
		pthread_mutex_unlock(&dongle->mutex);
		return ;
	}
	heap_pop(dongle->queue, &dongle->queue_size);
	dongle->cooldown = get_time_ms() + sim->dongle_cooldown;
	if (dongle->queue_size > 0)
		pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->mutex);
}
