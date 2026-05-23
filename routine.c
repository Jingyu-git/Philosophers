/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <jingywu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 21:49:01 by jingywu           #+#    #+#             */
/*   Updated: 2026/05/16 22:21:57 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	eat(t_philo *philo)
{
	pthread_mutex_lock(&philo->last_meal_mutex);
	philo->last_meal_time = get_time();
	pthread_mutex_unlock(&philo->last_meal_mutex);
	print_status(philo, "is eating");
	usleep_time(philo->table->time_to_eat, philo->table);
	pthread_mutex_lock(&philo->last_meal_mutex);
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->last_meal_mutex);
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
}

void	one_philo(t_philo *philo)
{
	pthread_mutex_lock(philo->left_fork);
	print_status(philo, "has taken a left fork");
	usleep_time(philo->table->time_to_die, philo->table);
	pthread_mutex_unlock(philo->left_fork);
}

void	join_threads(t_table *table, t_philo *philos)
{
	int	i;

	i = 0;
	while (i < table->number_of_philosophers)
	{
		pthread_join(philos[i].thread, NULL);
		i++;
	}
	pthread_join(table->monitor_thread, NULL);
}

int	life_cycle(t_philo *philo)
{
	print_status(philo, "is thinking");
	usleep(200);
	if (!take_forks(philo))
		return (0);
	if (!get_stop(philo->table))
	{
		pthread_mutex_unlock(philo->left_fork);
		pthread_mutex_unlock(philo->right_fork);
		return (0);
	}
	eat(philo);
	print_status(philo, "is sleeping");
	usleep_time(philo->table->time_to_sleep, philo->table);
	return (1);
}

void	*routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->table ->number_of_philosophers == 1)
	{
		one_philo(philo);
		return (NULL);
	}
	if (philo->id % 2 == 0)
		usleep(100);
	while (get_stop(philo->table))
	{
		if (!life_cycle(philo))
			return (NULL);
	}
	return (NULL);
}
