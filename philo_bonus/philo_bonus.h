/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 15:33:36 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/15 22:02:59 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_BONUS_H
# define PHILO_BONUS_H

# include <fcntl.h>
# include <limits.h>
# include <pthread.h>
# include <semaphore.h>
# include <signal.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <sys/wait.h>
# include <unistd.h>

# define LEFT_FORK "has taken a fork"
# define RIGHT_FORK "has taken a fork"
# define EATING "is eating"
# define DIED "died"
# define THINKING "is thinking"
# define SLEEPING "is sleeping"

typedef struct s_error
{
	char		*msg;
	int			exit_status;
}				t_error;

typedef struct s_data
{
	int			philo_nbr;
	long long	time;
	int			time_to_die;
	int			time_to_eat;
	int			time_to_sleep;
	int			must_eat;
	int			eat_total;
	sem_t		*semaphore;
	sem_t		*forks;
	sem_t		*print;
	sem_t		*meal;
	sem_t		*meal_nbr;
}				t_data;

typedef struct s_philo
{
	pthread_t	thread;
	pthread_t	thread_listner;
	pid_t		process;
	t_data		*data;
	int			index;
	char		*mut_name;
	long long	last_meal;
	sem_t		*meal_time;
	void		*next;
}				t_philo;

t_philo			*parsing(int ac, char **av);
void			set_error(t_error *error, char *msg, int exit_status);
int				ft_atoi(const char *nptr, t_error *error);
char			*ft_itoa(int n);
void			death_checker(t_philo *philo);
char			*ft_strdup(const char *s);
int				ma_sleep(long long time);
int				actions(t_philo *philo, char *action);
void			eat(t_philo *philo, long long *i);
long long		meal_method(t_philo *philo, char method, long long new_val);
t_data			*open_sems(t_data *data);
void			meal_nbr_checker(t_philo *philo);
void			cleaning(t_philo *philo);
void			*killer(t_philo *philo);
long long		time_stamp(void);

#endif