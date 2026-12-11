/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 15:48:54 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/18 11:25:53 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

int	ft_atoi(const char *nptr, t_error *error)
{
	unsigned long long	res;

	res = 0;
	if (*nptr == '-' || *nptr == '+')
	{
		if (*nptr == '-')
			return (set_error(error, "huh it's negative value\n", 1), 1);
		nptr++;
	}
	while (*nptr && (*nptr) >= '0' && (*nptr) <= '9')
	{
		res = (res * 10) + (*nptr - '0');
		if (res > INT_MAX)
			return (set_error(error, "it's more than int max\n", 1), 1);
		nptr++;
	}
	if (*nptr)
		return (set_error(error, "it's not a number\n", 1), 1);
	return (res);
}

int	ma_sleep(long long time)
{
	long long	timer;

	timer = time_stamp();
	while (1)
	{
		if (time_stamp() - timer >= time)
			break ;
		usleep(50);
	}
	return (0);
}

void	set_error(t_error *error, char *msg, int exit_status)
{
	if (error->exit_status == 0)
	{
		error->msg = ft_strdup(msg);
		error->exit_status = exit_status;
	}
}

long long	time_stamp(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

t_data	*open_sems(t_data *data)
{
	sem_unlink("semaphore");
	sem_unlink("forks");
	sem_unlink("print");
	sem_unlink("meal");
	sem_unlink("meal_nbr");
	data->semaphore = sem_open("semaphore", O_CREAT | O_EXCL, 0777, 0);
	data->forks = sem_open("forks", O_CREAT | O_EXCL, 0777, data->philo_nbr);
	data->print = sem_open("print", O_CREAT | O_EXCL, 0777, 1);
	data->meal = sem_open("meal", O_CREAT | O_EXCL, 0777, 1);
	data->meal_nbr = sem_open("meal_nbr", O_CREAT | O_EXCL, 0777, 0);
	if (data->meal_nbr == SEM_FAILED || data->forks == SEM_FAILED
		|| data->semaphore == SEM_FAILED || data->print == SEM_FAILED
		|| data->meal == SEM_FAILED)
		return (NULL);
	data->eat_total = data->must_eat * data->philo_nbr;
	data->time = time_stamp();
	return (data);
}
