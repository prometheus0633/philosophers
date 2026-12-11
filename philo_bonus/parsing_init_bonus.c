/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_init_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 15:37:05 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/18 11:25:28 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

t_data	*extract_input(int ac, char **av)
{
	t_error	*err;
	t_data	*data;

	data = (t_data *)malloc(sizeof(t_data));
	err = (t_error *)malloc(sizeof(t_error));
	if (!data || !err)
		return (NULL);
	err->exit_status = 0;
	err->msg = NULL;
	data->philo_nbr = ft_atoi(av[1], err);
	data->time_to_die = ft_atoi(av[2], err);
	data->time_to_eat = ft_atoi(av[3], err);
	data->time_to_sleep = ft_atoi(av[4], err);
	if (ac == 6)
		data->must_eat = ft_atoi(av[5], err);
	else
		data->must_eat = -1;
	if (err->exit_status == 1)
		return (printf("%s", err->msg), free(err->msg), free(err), free(data),
			NULL);
	if (data->philo_nbr > 200 || data->philo_nbr < 1 || data->time_to_die < 60
		|| data->time_to_eat < 60 || data->time_to_sleep < 60)
		return (printf("Error: Invalid input values\n"), free(err->msg),
			free(err), free(data), NULL);
	return (free(err->msg), free(err), data);
}

t_philo	*init_philos_helper(t_data *data, int i)
{
	t_philo	*philo;

	philo = (t_philo *)malloc(sizeof(t_philo));
	if (!philo)
		return (NULL);
	philo->data = data;
	philo->mut_name = ft_itoa(i + 1);
	sem_unlink(philo->mut_name);
	philo->meal_time = sem_open(philo->mut_name, O_CREAT | O_EXCL, 0777, 1);
	if (philo->meal_time == SEM_FAILED)
		return (NULL);
	philo->last_meal = data->time;
	philo->index = i + 1;
	return (philo);
}

t_philo	*init_philos(t_data *data)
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
		philo = init_philos_helper(data, i);
		if (philo == NULL)
			return (NULL);
		if (i == 0)
			head = philo;
		else
			prev->next = philo;
		prev = philo;
		i++;
	}
	return (prev->next = NULL, head);
}

t_philo	*parsing(int ac, char **av)
{
	t_philo	*philo;
	t_data	*data;

	if (ac != 6 && ac != 5)
		return (printf("Error: Invalid number of arguments\n"), NULL);
	data = extract_input(ac, av);
	if (!data)
		return (NULL);
	if (!open_sems(data))
		return (printf("Error: Failed to open semaphores\n"), free(data), NULL);
	if (data->must_eat == 0)
		return (printf("Error: Must eat cannot be zero\n"), free(data), NULL);
	philo = init_philos(data);
	if (!philo)
		return (printf("Error: Failed to create philosophers\n"), free(data),
			NULL);
	return (philo);
}
