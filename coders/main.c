/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmavrovo <dmavrovo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/24 19:38:14 by dmavrovo          #+#    #+#             */
/*   Updated: 2026/08/24 19:38:26 by dmavrovo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "simulation.h"
#include "sim_setup.h"
#include <stdio.h>
#include <string.h>
#include <limits.h>

static int	parse_int(const char *s, int *result)
{
	long	n;
	int		i;

	if (!s || !s[0])
		return (0);
	n = 0;
	i = 0;
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		n = n * 10 + s[i] - '0';
		if (n > INT_MAX)
			return (0);
		i++;
	}
	*result = (int)n;
	return (1);
}

static int	fill_args(char **argv, t_args *args)
{
	if (!parse_int(argv[1], &args->number_of_coders))
		return (0);
	if (!parse_int(argv[2], &args->time_to_burnout))
		return (0);
	if (!parse_int(argv[3], &args->time_to_compile))
		return (0);
	if (!parse_int(argv[4], &args->time_to_debug))
		return (0);
	if (!parse_int(argv[5], &args->time_to_refactor))
		return (0);
	if (!parse_int(argv[6], &args->number_of_compiles_required))
		return (0);
	if (!parse_int(argv[7], &args->dongle_cooldown))
		return (0);
	return (1);
}

static int	parse_args(char **argv, t_args *args)
{
	if (!fill_args(argv, args))
		return (0);
	if (args->number_of_coders < 1)
		return (0);
	if (strcmp(argv[8], "fifo") == 0)
		args->scheduler = SCHEDULER_FIFO;
	else if (strcmp(argv[8], "edf") == 0)
		args->scheduler = SCHEDULER_EDF;
	else
		return (0);
	return (1);
}

int	main(int argc, char **argv)
{
	t_args	args;
	t_sim	sim;

	if (argc != 9)
	{
		fprintf(stderr, "Usage: %s number_of_coders time_to_burnout "
			"time_to_compile time_to_debug time_to_refactor "
			"number_of_compiles_required dongle_cooldown scheduler\n", argv[0]);
		return (1);
	}
	if (!parse_args(argv, &args))
	{
		fprintf(stderr, "Error: invalid arguments\n");
		return (1);
	}
	if (sim_init(&sim, &args) != 0)
	{
		fprintf(stderr, "Error: initialization failed\n");
		return (1);
	}
	sim_run(&sim);
	sim_destroy(&sim);
	return (0);
}
