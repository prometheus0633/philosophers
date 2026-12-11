/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/08 20:21:43 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/18 11:21:37 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

t_data	*extract_data(int ac, char **av)
{
	t_data	*data;
	t_error	*err;

	data = malloc(sizeof(t_data));
	err = malloc(sizeof(t_error));
	if (!data || !err)
		return (NULL);
	err->exit_status = 0;
	err->msg = NULL;
	data->philo_nbr = ft_atoi(av[1], err);
	data->time_to_die = ft_atoi(av[2], err);
	data->time_to_eat = ft_atoi(av[3], err);
	data->time_to_sleep = ft_atoi(av[4], err);
	if (ac == 6)
		data->nbr_must_eat = ft_atoi(av[5], err);
	else
		data->nbr_must_eat = -1;
	if (err->exit_status == 1)
		return (printf("%s", err->msg), free(err->msg), free(err), free(data),
			NULL);
	if (data->philo_nbr > 200 || data->philo_nbr < 1 || data->time_to_die < 60
		|| data->time_to_eat < 60 || data->time_to_sleep < 60)
		return (printf("bad input. \n"), free(err->msg), free(err), free(data),
			NULL);
	return (free(err->msg), free(err), data);
}

t_philo	*init_philo(t_data *data, int i)
{
	t_philo	*philo;

	philo = malloc(sizeof(t_philo));
	if (!philo)
		return (NULL);
	philo->data = data;
	philo->index = i + 1;
	philo->eat_nbr = 0;
	philo->last_meal = time_stamp();
	philo->fork.right = (pthread_mutex_t *)malloc(sizeof(pthread_mutex_t));
	if (!philo->fork.right)
		return (free(philo), NULL);
	if (pthread_mutex_init(&philo->meal, NULL))
		return (free(philo), NULL);
	if (pthread_mutex_init(philo->fork.right, NULL))
		return (free(philo), NULL);
	return (philo);
}

t_philo	*create_philos(t_data *data)
{
	t_philo	*philo;
	t_philo	*head;
	t_philo	*prev;
	int		i;

	prev = NULL;
	head = NULL;
	i = 0;
	while (i < data->philo_nbr)
	{
		philo = init_philo(data, i);
		if (!philo)
			return (NULL);
		if (i == 0)
			head = philo;
		else
		{
			prev->next = philo;
			philo->fork.left = prev->fork.right;
		}
		prev = philo;
		i++;
	}
	head->fork.left = prev->fork.right;
	return (prev->next = NULL, head);
}

t_philo	*parsing(int ac, char **av)
{
	t_philo	*philo;
	t_data	*data;

	if (ac != 5 && ac != 6)
		return (printf("the number of arg not valid \n"), NULL);
	data = extract_data(ac, av);
	if (!data || data->nbr_must_eat == 0)
		return (NULL);
	data->status = true;
	data->total_eat = data->nbr_must_eat * data->philo_nbr;
	if (pthread_mutex_init(&data->status_mutex, NULL))
		return (NULL);
	if (pthread_mutex_init(&data->timer_mutex, NULL))
		return (NULL);
	if (pthread_mutex_init(&data->printing, NULL))
		return (NULL);
	if (pthread_mutex_init(&data->eat_total_mutex, NULL))
		return (NULL);
	data->time = time_stamp();
	philo = create_philos(data);
	if (!philo)
		return (printf("Error creating philosophers\n"), free(data), NULL);
	return (philo);
}
