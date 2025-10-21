#include "ft_printf/ft_printf.h"
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>
#include "minitalk.h"

volatile sig_atomic_t	g_ack = 0;

void	ack_handler(int sig)
{
	(void)sig;
	g_ack = 1;
}

void	send_bit(int pid, int bit)
{
	g_ack = 0;
	if (bit == 1)
		kill(pid, SIGUSR1);
	else
		kill(pid, SIGUSR2);
	while (!g_ack)
		usleep(402);
}

void	send_string(int pid, char *str)
{
	int	i;
	int	j;
	int	bit;

	i = 0;
	while (1)
	{
		j = 8;
		while (j--)
		{
			bit = (str[i] >> j) & 1;
			send_bit(pid, bit);
		}
		if (str[i] == '\0')
			break;
		i++;
	}
}

int	main(int ac, char **av)
{
	struct sigaction	sa;
	int					pid;

	if (ac != 3)
		return (ft_printf("Usage: %s PID string\n", av[0]), 1);
	pid = ft_atoi(av[1]);
	if (pid <= 0)
		return (ft_printf("Error: Invalid PID\n"), 1);
	sa.sa_handler = ack_handler;
	sigaction(SIGUSR1, &sa, NULL);
	send_string(pid, av[2]);
	return (0);
}