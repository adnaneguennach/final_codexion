#include "codexion.h"

int	is_valid_int(char *str)
{
	int	i;

	i = 0;
	if (strlen(str) > 10 || strlen(str) == 0)
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

long	ft_atol(char *str)
{
	long	result;
	int		i;

	if (!is_valid_int(str))
		return (-1);
	i = 0;
	result = 0;
	while (str[i])
	{
		result = result * 10 + (str[i] - '0');
		if (result > 2147483647)
			return (-1);
		i++;
	}
	return (result);
}

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	precise_usleep(long usec, t_sim *sim)
{
	long	start;

	start = get_time_ms();
	while ((get_time_ms() - start) * 1000 < usec && get_running(sim))
		usleep(200);
}

void	log_action(t_sim *sim, int coder_id, char *action)
{
	long	timestamp;

	pthread_mutex_lock(&sim->mutex);
	timestamp = get_time_ms() - sim->start_time;
	printf("%ld %d %s\n", timestamp, coder_id, action);
	pthread_mutex_unlock(&sim->mutex);
}
