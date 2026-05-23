/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <jingywu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/12 16:55:22 by jingywu           #+#    #+#             */
/*   Updated: 2026/05/16 22:34:05 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	destroy_all(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->number_of_philosophers)
	{
		pthread_mutex_destroy(&table->forks[i]);
		pthread_mutex_destroy(&table->philos[i].last_meal_mutex);
		i++;
	}
	pthread_mutex_destroy(&table->stop_mutex);
	pthread_mutex_destroy(&table->print_mutex);
}

int	check_death(t_table *table, t_philo *philo)
{
	long	last_meal_time;
	long	current_time;

	pthread_mutex_lock(&philo->last_meal_mutex);
	last_meal_time = philo->last_meal_time;
	pthread_mutex_unlock(&philo->last_meal_mutex);
	current_time = get_time();
	if (current_time - last_meal_time >= table->time_to_die)
	{
		pthread_mutex_lock(&table->print_mutex);
		pthread_mutex_lock(&table->stop_mutex);
		table->stop = 0;
		pthread_mutex_unlock(&table->stop_mutex);
		printf("%ld %d died\n",
			current_time - table->start_time, philo->id);
		pthread_mutex_unlock(&table->print_mutex);
		return (1);
	}
	return (0);
}

int	check_meals(t_table *table)
{
	int	i;

	i = 0;
	if (table->number_of_times_each_philosopher_must_eat == -1)
		return (0);
	while (i < table->number_of_philosophers)
	{
		pthread_mutex_lock(&table->philos[i].last_meal_mutex);
		if (table->philos[i].meals_eaten
			< table->number_of_times_each_philosopher_must_eat)
		{
			pthread_mutex_unlock(&table->philos[i].last_meal_mutex);
			return (0);
		}
		pthread_mutex_unlock(&table->philos[i].last_meal_mutex);
		i++;
	}
	pthread_mutex_lock(&table->print_mutex);
	pthread_mutex_lock(&table->stop_mutex);
	table->stop = 0;
	pthread_mutex_unlock(&table->stop_mutex);
	pthread_mutex_unlock(&table->print_mutex);
	return (1);
}

void	*monitor(void *arg)
{
	t_table	*table;
	int		i;

	table = (t_table *)arg;
	while (get_stop(table))
	{
		i = 0;
		while (i < table->number_of_philosophers)
		{
			if (check_death(table, &table->philos[i]))
				return (NULL);
			i++;
		}
		if (check_meals(table))
			return (NULL);
		usleep(100);
	}
	return (NULL);
}
