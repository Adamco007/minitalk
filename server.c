/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aghanam <aghanam@student.42vienna.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/06 03:06:33 by aghanam           #+#    #+#             */
/*   Updated: 2024/10/06 03:08:59 by aghanam          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minitalk.h"

volatile sig_atomic_t	g_bit_counter = 0;

static void	handle_sigint(t_server_data *data)
{
	if (data->message && data->free_flag == 2)
	{
		free(data->message);
		data->free_flag--;
	}
	if (data->length_bits && data->free_flag == 1)
	{
		free(data->length_bits);
		data->free_flag--;
	}
	write(1, "\nServer is shutting down.\n", 25);
	return ;
}

static void	handle_length_bits(int signum, t_server_data *data)
{
	int	i;

	if (data->length_bits == NULL)
	{
		data->length_bits = (char *)malloc(32);
		if (data->length_bits == NULL)
			exit(EXIT_FAILURE);
		data->free_flag++;
	}
	data->length_bits[g_bit_counter] = (signum == SIGUSR1);
	g_bit_counter++;
	if (g_bit_counter == 32)
	{
		data->message_length = 0;
		i = -1;
		while (++i < 32)
			data->message_length |= (data->length_bits[i] << (31 - i));
		if (data->message_length <= 0)
			return (free(data->length_bits), exit(EXIT_FAILURE));
		data->message = (char *)malloc(data->message_length + 1);
		if (data->message == NULL)
			return (free(data->length_bits), exit(EXIT_FAILURE));
		data->free_flag++;
	}
}

static void	handle_message_bits(int signum, t_server_data *data)
{
	data->current_bit = (data->current_bit << 1) | (signum == SIGUSR1);
	if (++g_bit_counter % 8 == 0)
	{
		data->message[(g_bit_counter - 32) / 8 - 1] = data->current_bit;
		data->current_bit = 0;
		if (g_bit_counter == 32 + (data->message_length * 8))
		{
			data->message[data->message_length] = '\0';
			write(1, data->message, data->message_length);
			write(1, "\n", 1);
			free(data->message);
			free(data->length_bits);
			data->free_flag = 0;
			g_bit_counter = 0;
			data->message_length = 0;
			data->length_bits = NULL;
		}
	}
}

static void	handle_signal(int signum, siginfo_t *info, void *context)
{
	static t_server_data	data = {0};

	(void)context;
	if (signum == SIGINT)
		handle_sigint(&data);
	if (g_bit_counter < 32)
		handle_length_bits(signum, &data);
	else
		handle_message_bits(signum, &data);
	acknowledge_bit(info->si_pid);
}

int	main(void)
{
	struct sigaction	sa;

	ft_putnbr(getpid());
	write(1, "\n", 1);
	sa.sa_sigaction = handle_signal;
	sa.sa_flags = SA_SIGINFO;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	sigaction(SIGINT, &sa, NULL);
	if (sigaction(SIGUSR1, &sa, NULL) == -1
		|| sigaction(SIGUSR2, &sa, NULL) == -1 || sigaction(SIGINT, &sa, NULL))
	{
		write(2, "Error receiving signals\n", 24);
		return (1);
	}
	while (1)
		pause();
	return (0);
}
