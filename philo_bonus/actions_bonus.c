/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 23:11:33 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/15 21:55:44 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

int	actions(t_philo *philo, char *action)
{
	long long	time;

	time = time_stamp() - philo->data->time;
	sem_wait(philo->data->print);
	printf("%lld %d %s\n", time, philo->index, action);
	sem_post(philo->data->print);
	return (0);
}

void	meal_nbr_checker(t_philo *philo)
{
	t_philo	*tmp;
	int		i;

	i = 0;
	tmp = philo;
	while (i < tmp->data->philo_nbr)
	{
		sem_wait(tmp->data->meal_nbr);
		i++;
	}
	while (tmp)
	{
		kill(tmp->process, 1);
		tmp = tmp->next;
	}
}

void	death_checker(t_philo *philo)
{
	int			i;
	long long	time;

	i = 0;
	while (1)
	{
		if (time_stamp() - meal_method(philo, 'g',
				0) > philo->data->time_to_die)
		{
			time = time_stamp() - philo->data->time;
			sem_wait(philo->data->print);
			printf("%lld %d died\n", time, philo->index);
			while (i < philo->data->philo_nbr)
			{
				sem_post(philo->data->meal_nbr);
				i++;
			}
			sem_post(philo->meal_time);
			sem_post(philo->data->semaphore);
		}
		usleep(2000);
	}
}

void	*killer(t_philo *philo)
{
	if (philo->data->must_eat != -1)
		return (NULL);
	sem_wait(philo->data->semaphore);
	while (philo)
	{
		kill(philo->process, 1);
		philo = philo->next;
	}
	return (NULL);
}

void	eat(t_philo *philo, long long *i)
{
	sem_wait(philo->data->forks);
	actions(philo, RIGHT_FORK);
	sem_wait(philo->data->forks);
	actions(philo, LEFT_FORK);
	meal_method(philo, 's', time_stamp());
	actions(philo, EATING);
	meal_method(philo, 's', time_stamp());
	ma_sleep(philo->data->time_to_eat);
	sem_post(philo->data->forks);
	sem_post(philo->data->forks);
	*i += 1;
	if (philo->data->must_eat != -1 && *i == philo->data->must_eat)
		sem_post(philo->data->meal_nbr);
}
