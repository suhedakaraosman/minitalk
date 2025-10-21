#ifndef MINITALK_H
# define MINITALK_H

# include <signal.h>
# include <unistd.h>
# include <stdlib.h>
# include "ft_printf/ft_printf.h"

void	handler(int sig, siginfo_t *info, void *context);
void	ack_handler(int sig);
void	send_bit(int pid, int bit);
void	send_string(int pid, char *str);
int		ft_atoi(const char *nptr);

#endif