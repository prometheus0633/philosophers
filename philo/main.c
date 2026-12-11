/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/08 20:07:40 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/19 10:56:03 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	death_checker(t_philo *philo, t_philo *head)
{
	bool	status;

	status = true;
	usleep(4000);
	while (status)
	{
		if (time_stamp() - meal_method(philo, 'g',
				0) > philo->data->time_to_die)
		{
			status_method(philo, 's', false);
			pthread_mutex_lock(&philo->data->printing);
			printf("%lld %d %s\n", time_stamp() - philo->data->time,
				philo->index, DIED);
			pthread_mutex_unlock(&philo->data->printing);
		}
		philo = philo->next;
		if (philo == NULL)
			philo = head;
		status = status_method(philo, 'g', NULL);
	}
}

void	*sim(void *philo)
{
	if (((t_philo *)philo)->index % 2 == 0)
		ma_sleep((t_philo *)philo);
	while (1)
	{
		if (actions((t_philo *)philo, THINKING) == 1)
			break ;
		if (take_forks((t_philo *)philo) == 1)
			break ;
		if (eat((t_philo *)philo) == 1)
			break ;
		if (ma_sleep((t_philo *)philo) == 1)
			break ;
	}
	return (NULL);
}

int	main(int ac, char **av)
{
	t_philo	*philo;
	t_philo	*tmp;

	philo = parsing(ac, av);
	if (!philo)
		return (1);
	tmp = philo;
	tmp->data->time = time_stamp();
	while (tmp)
	{
		if (pthread_create(&tmp->thread, NULL, &sim, tmp))
			break ;
		tmp = tmp->next;
	}
	tmp = philo;
	death_checker(tmp, philo);
	join_and_clean(philo);
}
