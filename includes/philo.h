/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 08:56:24 by fel-khat          #+#    #+#             */
/*   Updated: 2025/09/22 08:56:27 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>
# include <string.h>

# define MAX_PHILOS 1000

typedef struct s_data	t_data;

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long			last_meal_time;
	pthread_t		thread;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	t_data			*data;
}	t_philo;

typedef struct s_data
{
	int				nb_philos;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	int				meals_required;
	int				simulation_stop;
	long			start_time;
	t_philo			philos[MAX_PHILOS];
	pthread_mutex_t	forks[MAX_PHILOS];
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	data_mutex;
	pthread_mutex_t	meal_mutex;
}	t_data;

int		parse_args(int argc, char **argv, t_data *data);
int		validate_input_format(int argc, char **argv);
void	assign_parsed_values(int argc, char **argv, t_data *data);
int		validate_basic_args(t_data *data);
int		validate_args(t_data *data);
int		init_data(t_data *data);
void	init_philos(t_data *data);

long	ft_atol(const char *str);
int		ft_isdigit(char c);
long	get_time(void);
void	ft_usleep(long time);
void	print_status(t_philo *philo, char *status);
int		should_print_status(t_philo *philo);

void	*philosopher_routine(void *arg);
void	philosopher_init_timing(t_philo *philo);
void	philosopher_think(t_philo *philo);
int		start_simulation(t_data *data);
void	print_simulation_info(t_data *data);
int		create_philosopher_threads(t_data *data);
void	join_philosopher_threads(t_data *data);
void	monitor_philosophers(t_data *data);

void	cleanup(t_data *data);
int		check_death(t_data *data);
int		check_meals_complete(t_data *data);
int		count_finished_philos(t_data *data);

#endif