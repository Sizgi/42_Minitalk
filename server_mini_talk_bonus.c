/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server_mini_talk_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sizgi <sizgi@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/04 14:26:48 by sizgi             #+#    #+#             */
/*   Updated: 2025/04/09 15:31:21 by sizgi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_talk_bonus.h"

int	signal_source_check(int *pid, pid_t info_pid)
{
	if (*pid == 0)
	{
		*pid = info_pid;
		if (kill(*pid, SIGUSR1) == -1)
			exit(write(2, "kill error -signal_handler_1\n", 29));
		return (1);
	}
	if (info_pid != *pid)
	{
		if (kill(info_pid, SIGUSR2) == -1)
			exit(write(2, "kill error -signal_handler_2\n", 29));
		return (1);
	}
	return (0);
}

int	after_bit_reads(char *message, char a, int *pid, pid_t info_pid)
{
	static int	char_count = 0;

	message[char_count] = a;
	if (message[char_count] == '\0')
	{
		ft_printf("%s\n", message);
		*pid = 0;
		if (kill(info_pid, SIGUSR2) == -1)
			exit(write(2, "kill error -signal_handler_3\n", 29));
		a = 0;
		char_count = 0;
		return (1);
	}
	char_count++;
	return (0);
}

void	signal_handler(int signal, siginfo_t *info, void *context)
{
	static char	a = 0;
	static char	message[10000000];
	static int	pid = 0;
	static int	z = 7;

	context = NULL;
	if (signal_source_check(&pid, info->si_pid) == 1)
		return ;
	if (signal == SIGUSR1)
		a |= 1 << z;
	z--;
	if (z < 0)
	{
		z = 7;
		if (after_bit_reads(message, a, &pid, info->si_pid) == 1)
			return ;
		a = 0;
	}
	if (kill(info->si_pid, SIGUSR1) == -1)
		exit(write(2, "kill error -signal_handler_4\n", 29));
}

int	main(void)
{
	struct sigaction	sa;

	ft_printf("Server PID: %d\n", getpid());
	sa.sa_sigaction = signal_handler;
	if (sigemptyset(&sa.sa_mask) == -1)
		exit(write(2, "sigemptyset error\n", 18));
	sa.sa_flags = SA_SIGINFO;
	if (sigaction(SIGUSR1, &sa, NULL) == -1 || sigaction(SIGUSR2, &sa, NULL)
		== -1)
		exit(write(2, "sigaction error\n", 16));
	while (1)
		pause();
	return (0);
}
