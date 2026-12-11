/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   methods_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 23:15:16 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/15 22:07:42 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

long long	meal_method(t_philo *philo, char method, long long new_val)
{
	long long	meal;

	meal = new_val;
	sem_wait(philo->meal_time);
	if (method == 'g')
		meal = philo->last_meal;
	else if (method == 's')
	{
		if (time_stamp() - philo->last_meal <= philo->data->time_to_die)
			philo->last_meal = new_val;
	}
	sem_post(philo->meal_time);
	return (meal);
}
