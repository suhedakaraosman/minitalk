#ifndef MINITALK_H
# define MINITALK_H

# include <signal.h>
# include <unistd.h>
# include <stdlib.h>

static void	receive_signal(int sig, siginfo_t *info, void *context);
static void	print_pid(pid_t pid);
void	handle_ack(int sig);
void	send_char(pid_t pid, unsigned char c);
int		ft_atoi(const char *str);

#endif
