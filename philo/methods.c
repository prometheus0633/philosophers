/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   methods.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/08 21:45:46 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/18 11:21:14 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

bool	status_method(t_philo *philos, char method, bool new_val)
{
	bool	status;

	status = new_val;
	pthread_mutex_lock(&philos->data->status_mutex);
	if (method == 'g')
		status = philos->data->status;
	else if (method == 's')
		philos->data->status = new_val;
	pthread_mutex_unlock(&philos->data->status_mutex);
	return (status);
}

long long	meal_method(t_philo *philos, char method, long long new_val)
{
	long long	meal;

	meal = new_val;
	pthread_mutex_lock(&philos->meal);
	if (method == 'g')
		meal = philos->last_meal;
	else if (method == 's')
		philos->last_meal = new_val;
	pthread_mutex_unlock(&philos->meal);
	return (meal);
}

int	meal_nbr_total(t_philo *philos, char method, int new_val)
{
	int	meal;

	meal = new_val;
	if (method == 'g')
	{
		pthread_mutex_lock(&philos->data->eat_total_mutex);
		meal = philos->data->total_eat;
		pthread_mutex_unlock(&philos->data->eat_total_mutex);
	}
	else if (method == 's')
	{
		pthread_mutex_lock(&philos->data->eat_total_mutex);
		philos->data->total_eat--;
		pthread_mutex_unlock(&philos->data->eat_total_mutex);
	}
	return (meal);
}
