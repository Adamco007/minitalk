/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aghanam <aghanam@student.42vienna.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/06 03:05:54 by aghanam           #+#    #+#             */
/*   Updated: 2024/10/06 03:06:23 by aghanam          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static volatile int	g_signal_received = 0;

void	send_bit(pid_t pid, unsigned char bit)
{
	int	index;

	index = 7;
	while (index >= 0)
	{
		g_signal_received = 0;
		if (bit & (1 << index))
			kill(pid, SIGUSR1);
		else
			kill(pid, SIGUSR2);
		while (!g_signal_received)
			usleep(100);
		index--;
	}
}

void	transmit_message(pid_t server_pid, char *msg)
{
	int	msg_length;
	int	index;

	msg_length = ft_strlen(msg);
	index = 31;
	while (index >= 0)
	{
		g_signal_received = 0;
		if (msg_length & (1 << index))
			kill(server_pid, SIGUSR1);
		else
			kill(server_pid, SIGUSR2);
		while (!g_signal_received)
			usleep(100);
		index--;
	}
	index = 0;
	while (msg[index] != '\0')
		send_bit(server_pid, msg[index++]);
}

void	acknowledgment_handler(int signum, siginfo_t *info, void *context)
{
	(void)info;
	(void)context;
	if (signum == SIGUSR1)
		g_signal_received = 1;
}

int	main(int argc, char *argv[])
{
	pid_t				server_pid;
	struct sigaction	sa;

	if (argc == 3)
	{
		if (!*argv[2])
			return (1);
		sa.sa_sigaction = acknowledgment_handler;
		sa.sa_flags = SA_SIGINFO;
		sigemptyset(&sa.sa_mask);
		if (sigaction(SIGUSR1, &sa, NULL) == -1 || sigaction(SIGUSR2, &sa,
				NULL) == -1)
		{
			write(2, "Error sending signals\n", 22);
			return (1);
		}
		server_pid = ft_atoi(argv[1]);
		if (server_pid <= 0)
			return (write(2, "Invalid server PID\n", 19), 1);
		transmit_message(server_pid, argv[2]);
		return (0);
	}
	else
		return (write(2, "./client <server_pid> <message>\n", 32), 1);
}
