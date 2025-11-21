/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 08:58:11 by fel-khat          #+#    #+#             */
/*   Updated: 2025/09/22 08:58:13 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <limits.h>

int	ft_isdigit(char c)
{
	return (c >= '0' && c <= '9');
}

static int	handle_overflow(long result, char digit, int sign)
{
	if (result > LONG_MAX / 10 || (result == LONG_MAX / 10
			&& (digit - '0') > LONG_MAX % 10))
	{
		if (sign == 1)
			return (1);
		else
			return (-1);
	}
	return (0);
}

static void	skip_whitespace_and_sign(const char *str, int *i, int *sign)
{
	while (str[*i] == ' ' || (str[*i] >= '\t' && str[*i] <= '\r'))
		(*i)++;
	if (str[*i] == '-' || str[*i] == '+')
	{
		if (str[*i] == '-')
			*sign = -1;
		(*i)++;
	}
}

long	ft_atol(const char *str)
{
	long	result;
	int		sign;
	int		i;
	int		overflow;

	result = 0;
	sign = 1;
	i = 0;
	skip_whitespace_and_sign(str, &i, &sign);
	while (str[i] && ft_isdigit(str[i]))
	{
		overflow = handle_overflow(result, str[i], sign);
		if (overflow == 1)
			return (LONG_MAX);
		if (overflow == -1)
			return (LONG_MIN);
		result = result * 10 + (str[i] - '0');
		i++;
	}
	return (result * sign);
}
