/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/08 20:00:00 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/18 17:23:48 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <limits.h>
# include <pthread.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

# define LEFT_FORK "has taken a fork"
# define RIGHT_FORK "has taken a fork"
# define EATING "is eating"
# define DIED "died"
# define THINKING "is thinking"
# define SLEEPING "is sleeping"

typedef struct s_data
{
	int				philo_nbr;
	long			time;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				nbr_must_eat;
	int				total_eat;
	bool			status;
	pthread_mutex_t	printing;
	pthread_mutex_t	eat_total_mutex;
	pthread_mutex_t	status_mutex;
	pthread_mutex_t	timer_mutex;
}					t_data;

typedef struct s_error
{
	char			*msg;
	int				exit_status;
}					t_error;

typedef struct s_fork
{
	pthread_mutex_t	*right;
	pthread_mutex_t	*left;
}					t_fork;

typedef struct s_philo
{
	pthread_t		thread;
	t_fork			fork;
	t_data			*data;
	int				index;
	int				eat_nbr;
	long long		last_meal;
	void			*next;
	pthread_mutex_t	meal;
}					t_philo;

int					ft_atoi(const char *nptr, t_error *error);
long long			time_stamp(void);
t_philo				*parsing(int ac, char **av);
void				set_error(t_error *error, char *msg, int exit_status);
long long			meal_method(t_philo *philos, char method,
						long long new_val);
int					meal_nbr_total(t_philo *philos, char method, int new_val);
bool				status_method(t_philo *philos, char method, bool new_val);
int					actions(t_philo *philos, char *action);
int					sleeping(long long time, t_philo *philos);
int					eat(t_philo *philo);
int					ma_sleep(t_philo *philo);
int					take_forks(t_philo *philo);
void				join_and_clean(t_philo *philo);
char				*ft_strdup(const char *s);

#endif