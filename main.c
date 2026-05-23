/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <jingywu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 21:53:30 by jingywu           #+#    #+#             */
/*   Updated: 2026/05/16 16:08:47 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	init_philos(t_table *table, t_philo *philos)
{
	int	i;

	i = 0;
	table->philos = philos;
	table->forks = malloc(
			sizeof(pthread_mutex_t) * table->number_of_philosophers);
	if (!table -> forks)
		return ;
	while (i < table->number_of_philosophers)
	{
		pthread_mutex_init(&table->forks[i], NULL);
		pthread_mutex_init(&philos[i].last_meal_mutex, NULL);
		philos[i].last_meal_time = get_time();
		philos[i].meals_eaten = 0;
		i++;
	}
}

void	init_table(t_table *table, int argc, char **argv)
{
	table->number_of_philosophers = ft_atoi(argv[1]);
	table->time_to_die = ft_atoi(argv[2]);
	table->time_to_eat = ft_atoi(argv[3]);
	table->time_to_sleep = ft_atoi(argv[4]);
	table->stop = 1;
	pthread_mutex_init(&table->stop_mutex, NULL);
	pthread_mutex_init(&table->print_mutex, NULL);
	if (argc == 6)
		table->number_of_times_each_philosopher_must_eat = ft_atoi(argv[5]);
	else
		table->number_of_times_each_philosopher_must_eat = -1;
}

int	check_args(int argc, char **argv)
{
	int	i;
	int	j;

	if (argc != 5 && argc != 6)
		return (0);
	i = 1;
	while (i < argc)
	{
		if (ft_atoi(argv[i]) <= 0)
			return (0);
		j = 0;
		while (argv[i][j])
		{
			if (argv[i][j] < '0' || argv[i][j] > '9')
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

void	start_threads(t_table *table, t_philo *philos)
{
	int	i;

	i = 0;
	while (i < table->number_of_philosophers)
	{
		philos[i].id = i + 1;
		philos[i].table = table;
		philos[i].left_fork = &table->forks[i];
		philos[i].right_fork
			= &table->forks[(i + 1) % table->number_of_philosophers];
		if (pthread_create(&philos[i].thread, NULL, routine, &philos[i]) != 0)
			return ;
		i++;
	}
	if (pthread_create(&table->monitor_thread, NULL, monitor, table))
		return ;
}

int	main(int argc, char **argv)
{
	t_philo	*philos;
	t_table	table;

	if (!check_args(argc, argv))
	{
		printf("Error: Invalid arguments\n");
		return (1);
	}
	init_table(&table, argc, argv);
	table.start_time = get_time();
	philos = malloc(sizeof(t_philo) * table.number_of_philosophers);
	if (!philos)
		return (1);
	init_philos(&table, philos);
	start_threads(&table, philos);
	join_threads(&table, philos);
	destroy_all(&table);
	free(philos);
	free(table.forks);
	return (0);
}
