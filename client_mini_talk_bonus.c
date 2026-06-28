/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client_mini_talk_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sizgi <sizgi@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/04 14:32:44 by sizgi             #+#    #+#             */
/*   Updated: 2025/04/09 15:31:29 by sizgi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_talk_bonus.h"

static char	*g_argument;

int	mt_atoi(const char *nptr, int *arg_i)
{
	int		i;
	long	result;
	int		sign;
	long	max;

	max = 2147483647;
	i = 0;
	result = 0;
	sign = 1;
	while (nptr[i] != '\0')
	{
		if (!(nptr[i] >= '0' && nptr[i] <= '9') || (i == 0 && nptr[i] == '0'))
		{
			*arg_i = 1;
			return (1);
		}
		result = result * 10 + (nptr[i] - '0');
		if ((result * sign > max) || (result * sign < -(max + 1)) || i > 10)
			*arg_i = 1;
		i++;
	}
	return (result * sign);
}

void	char_to_signal(pid_t pid, char c)
{
	static int	i = 7;

	if (i < 0)
		i = 7;
	if ((c >> i) & 1)
	{
		if (kill(pid, SIGUSR1) == -1)
			exit(write(2, "kill error -char_to_signal_1\n", 29));
	}
	else
	{
		if (kill(pid, SIGUSR2) == -1)
			exit(write(2, "kill error -char_to_signal_2\n", 29));
	}
	i--;
}

void	pid_and_signal_check(int signal, int *pid, pid_t info_pid, int *i)
{
	if (*pid == 0)
		*pid = info_pid;
	if (info_pid != *pid)
	{
		if (kill(*pid, SIGUSR2) == -1)
			exit(write(2, "kill error -signal_handler\n", 27));
	}
	if (signal == SIGUSR2)
	{
		*i = 0;
		*pid = 0;
		exit(0);
	}
}

void	signal_handler(int signal, siginfo_t *info, void *context)
{
	static int	i = 0;
	static int	pid = 0;
	static int	counter = 0;

	context = NULL;
	pid_and_signal_check(signal, &pid, info->si_pid, &i);
	if (counter == 8)
	{
		i++;
		counter = 0;
	}
	if (g_argument[i] == '\0')
		char_to_signal(info->si_pid, '\0');
	else
	{
		counter++;
		char_to_signal(info->si_pid, g_argument[i]);
	}
}

int	main(int argc, char **argv)
{
	pid_t				server_pid;
	struct sigaction	sa;
	int					check;

	check = 0;
	sa.sa_sigaction = signal_handler;
	if (sigemptyset(&sa.sa_mask) == -1)
		return (write(2, "Sigemptyset error\n", 18));
	sa.sa_flags = SA_SIGINFO;
	if (sigaction(SIGUSR1, &sa, NULL) == -1 || sigaction(SIGUSR2, &sa, NULL)
		== -1)
		return (write(2, "Sigaction error\n", 16));
	if (argc != 3)
		return (write(2, "Invalid argument count\n", 23));
	else
	{
		g_argument = argv[2];
		server_pid = mt_atoi(argv[1], &check);
		if (check == 1)
			return (write(2, "Invalid pid form\n", 17));
		if (kill(server_pid, SIGUSR2) == -1)
			return (write(2, "pid/kill error\n", 15));
		while (1)
			pause();
	}
}
