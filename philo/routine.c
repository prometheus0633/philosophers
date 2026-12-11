/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/08 21:44:20 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/19 10:58:59 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	actions(t_philo *philos, char *action)
{
	int	status;

	pthread_mutex_lock(&philos->data->printing);
	if (status_method(philos, 'g', NULL))
	{
		printf("%lld %d %s\n", time_stamp() - philos->data->time, philos->index,
			action);
		status = 0;
	}
	else
		status = 1;
	pthread_mutex_unlock(&philos->data->printing);
	return (status);
}

int	sleeping(long long time, t_philo *philos)
{
	bool		status;
	long long	timer;

	status = true;
	timer = time_stamp();
	while (status)
	{
		if (time_stamp() - timer >= time)
			break ;
		status = status_method(philos, 'g', NULL);
	}
	return (0);
}

int	put_forks(pthread_mutex_t *right, pthread_mutex_t *left)
{
	if (left)
		pthread_mutex_unlock(left);
	if (right)
		pthread_mutex_unlock(right);
	return (0);
}

int	take_forks(t_philo *philo)
{
	pthread_mutex_lock(philo->fork.right);
	if (actions(philo, RIGHT_FORK) == 1)
	{
		pthread_mutex_unlock(philo->fork.right);
		return (1);
	}
	if (philo->data->philo_nbr == 1)
	{
		sleeping(philo->data->time_to_die, philo);
		pthread_mutex_unlock(philo->fork.right);
		return (1);
	}
	pthread_mutex_lock(philo->fork.left);
	if (actions(philo, LEFT_FORK) == 1)
	{
		put_forks(philo->fork.right, philo->fork.left);
		return (1);
	}
	return (0);
}

int	eat(t_philo *philo)
{
	meal_method(philo, 's', time_stamp());
	if (actions(philo, EATING) == 1)
	{
		put_forks(philo->fork.right, philo->fork.left);
		return (1);
	}
	if (sleeping(philo->data->time_to_eat, philo) == 1)
	{
		put_forks(philo->fork.right, philo->fork.left);
		return (1);
	}
	put_forks(philo->fork.right, philo->fork.left);
	if (philo->data->nbr_must_eat != -1)
	{
		if (philo->eat_nbr != philo->data->nbr_must_eat)
		{
			philo->eat_nbr++;
			pthread_mutex_lock(&philo->data->eat_total_mutex);
			philo->data->total_eat--;
			pthread_mutex_unlock(&philo->data->eat_total_mutex);
		}
	}
	if (meal_nbr_total(philo, 'g', 0) == 0)
		status_method(philo, 's', false);
	return (0);
}
