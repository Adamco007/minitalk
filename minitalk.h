/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minitalk.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aghanam <aghanam@student.42vienna.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/06 03:07:56 by aghanam           #+#    #+#             */
/*   Updated: 2024/10/06 03:10:21 by aghanam          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#ifndef MINITALK_H
# define MINITALK_H

# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <limits.h>

typedef struct s_server_data
{
	int					message_length;
	char				*length_bits;
	int					current_bit;
	char				*message;
	int					free_flag;
}						t_server_data;

void	acknowledge_bit(int client_pid);
int		ft_atoi(char *str);
void	ft_putnbr(int n);
size_t	ft_strlen(const char *str);

#endif
