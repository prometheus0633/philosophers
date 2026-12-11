/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_2_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 23:19:23 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/18 11:25:42 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

static size_t	nbrlen(int n)
{
	size_t	size;

	size = 0;
	if (n < 0)
		size++;
	while (n)
	{
		n /= 10;
		size++;
	}
	return (size);
}

char	*ft_itoa(int n)
{
	size_t	size;
	char	*res;

	if (n == 0)
		return (ft_strdup("0"));
	else if (n == -2147483648)
		return (ft_strdup("-2147483648"));
	size = nbrlen(n);
	res = (char *)malloc((size + 1) * sizeof(char));
	if (!res)
		return (NULL);
	if (n < 0)
	{
		n = -n;
		res[0] = '-';
	}
	res[size] = '\0';
	while (n)
	{
		size--;
		res[size] = n % 10 + 48;
		n /= 10;
	}
	return (res);
}

char	*ft_strdup(const char *s)
{
	char	*ptr;
	size_t	i;
	size_t	len;

	len = 0;
	while (s[len++])
		;
	ptr = (char *)malloc(sizeof(char) * (--len + 1));
	if (!ptr)
	{
		return (NULL);
	}
	i = 0;
	while (s[i])
	{
		ptr[i] = s[i];
		i++;
	}
	ptr[i] = '\0';
	return (ptr);
}

void	cleaning(t_philo *philo)
{
	t_philo	*tmp;

	sem_close(philo->data->forks);
	sem_unlink("forks");
	sem_close(philo->data->semaphore);
	sem_unlink("semaphore");
	sem_close(philo->data->print);
	sem_unlink("print");
	sem_close(philo->data->meal);
	sem_unlink("meal");
	sem_close(philo->data->meal_nbr);
	sem_unlink("meal_nbr");
	free(philo->data);
	tmp = philo;
	while (philo)
	{
		tmp = philo;
		sem_close(philo->meal_time);
		sem_unlink(philo->mut_name);
		free(philo->mut_name);
		philo = philo->next;
		free(tmp);
	}
}
