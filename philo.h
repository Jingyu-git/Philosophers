/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <jingywu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 21:38:36 by jingywu           #+#    #+#             */
/*   Updated: 2026/05/16 16:11:28 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <sys/time.h>

typedef struct s_philo	t_philo;
typedef struct s_table	t_table;

typedef struct s_table
{
	int				stop;
	int				number_of_philosophers;
	int				number_of_times_each_philosopher_must_eat;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	long			start_time;
	pthread_mutex_t	*forks;
	pthread_mutex_t	stop_mutex;
	t_philo			*philos;
	pthread_t		monitor_thread;
	pthread_mutex_t	print_mutex;
}	t_table;

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	pthread_t		thread;
	t_table			*table;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	long			last_meal_time;
	pthread_mutex_t	last_meal_mutex;
}	t_philo;

void	*routine(void *arg);
long	get_time(void);
void	*monitor(void *arg);
int		ft_atoi(const char *str);
int		get_stop(t_table *table);
void	init_table(t_table *table, int argc, char **argv);
void	init_philos(t_table *table, t_philo *philos);
void	usleep_time(long time, t_table *table);
void	print_status(t_philo *philo, char *status);
int		take_forks(t_philo *philo);
void	eat(t_philo *philo);
int		take_forks_even(t_philo *philo);
int		take_forks_odd(t_philo *philo);
void	destroy_all(t_table *table);
void	one_philo(t_philo *philo);
int		check_args(int argc, char **argv);
void	start_threads(t_table *table, t_philo *philos);
void	join_threads(t_table *table, t_philo *philos);
int		check_death(t_table *table, t_philo *philo);
int		check_meals(t_table *table);
int		life_cycle(t_philo *philo);
#endif