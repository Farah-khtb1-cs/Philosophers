/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 08:57:40 by fel-khat          #+#    #+#             */
/*   Updated: 2025/09/22 08:57:41 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	is_valid_number(char *str)
{
	int	i;

	if (!str || str[0] == '\0')
		return (0);
	i = 0;
	if (str[0] == '+')
		i = 1;
	if (str[i] == '\0')
		return (0);
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	if (str[0] == '0' && str[1] == '\0')
		return (1);
	if (str[0] == '0' || (str[0] == '+' && str[1] == '0'))
		return (0);
	return (1);
}

int	validate_input_format(int argc, char **argv)
{
	int	i;

	if (argc != 5 && argc != 6)
	{
		printf("Error: Invalid number of arguments.\n");
		printf("Usage: %s number_of_philosophers time_to_die ", argv[0]);
		printf("time_to_eat time_to_sleep ");
		printf("[number_of_times_each_philosopher_must_eat]\n");
		return (1);
	}
	i = 1;
	while (i < argc)
	{
		if (!is_valid_number(argv[i]))
		{
			printf("Error: Invalid input '%s'. "
				"All arguments must be non-negative integers.\n", argv[i]);
			return (1);
		}
		i++;
	}
	return (0);
}

void	assign_parsed_values(int argc, char **argv, t_data *data)
{
	data->nb_philos = ft_atol(argv[1]);
	data->time_to_die = ft_atol(argv[2]);
	data->time_to_eat = ft_atol(argv[3]);
	data->time_to_sleep = ft_atol(argv[4]);
	data->meals_required = -1;
	if (argc == 6)
		data->meals_required = ft_atol(argv[5]);
	data->simulation_stop = 0;
}

int	parse_args(int argc, char **argv, t_data *data)
{
	if (validate_input_format(argc, argv) != 0)
		return (1);
	assign_parsed_values(argc, argv, data);
	if (validate_args(data) != 0)
		return (1);
	return (0);
}
