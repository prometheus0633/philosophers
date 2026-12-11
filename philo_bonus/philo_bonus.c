/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 02:30:15 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/18 11:00:28 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

void	routine(t_philo *philo)
{
	long long	i;

	i = 0;
	pthread_create(&philo->thread, NULL, (void *)death_checker, philo);
	pthread_detach(philo->thread);
	if (philo->index % 2 == 0)
	{
		actions(philo, SLEEPING);
		ma_sleep(philo->data->time_to_sleep);
	}
	while (1)
	{
		usleep(500);
		actions(philo, THINKING);
		eat(philo, &i);
		actions(philo, SLEEPING);
		ma_sleep(philo->data->time_to_sleep);
	}
}

void	create_philos(t_philo *philo)
{
	t_philo	*tmp;

	tmp = philo;
	tmp->data->time = time_stamp();
	while (tmp)
	{
		tmp->process = fork();
		if (tmp->process == -1)
			exit(1);
		if (tmp->process == 0)
			routine(tmp);
		else
			tmp = tmp->next;
	}
	tmp = philo;
	pthread_create(&tmp->thread, NULL, (void *)meal_nbr_checker, tmp);
	pthread_detach(tmp->thread);
	tmp = philo;
	killer(tmp);
	tmp = philo;
	while (tmp)
	{
		waitpid(tmp->process, NULL, 0);
		tmp = tmp->next;
	}
}

int	main(int ac, char **av)
{
	t_philo	*philo;

	philo = parsing(ac, av);
	if (!philo)
		return (1);
	create_philos(philo);
	cleaning(philo);
	return (0);
}
