#include "ft_printf/ft_printf.h"
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>
#include "minitalk.h"

unsigned char	g_char;
int				g_bit;
int				g_client_pid;

void	handler(int sig, siginfo_t *info, void *context)
{
	(void)context;
	
	if (g_client_pid == 0)
		g_client_pid = info->si_pid;
	else if (info->si_pid != g_client_pid)
	{
		kill(info->si_pid, SIGUSR2);
		return;
	}
	
	g_char = (g_char << 1) | (sig == SIGUSR1);
	g_bit++;
	
	if (g_bit == 8)
	{
		if (g_char == '\0')
		{
			write(1, "\n", 1);
			kill(info->si_pid, SIGUSR1);
			g_char = 0;
			g_bit = 0;
			g_client_pid = 0;
		}
		else
		{
			write(1, &g_char, 1);
			g_char = 0;
			g_bit = 0;
		}
	}
	kill(info->si_pid, SIGUSR1);
}

int	main(void)
{
	struct sigaction	sa;

	ft_printf("PID: %d\n", getpid());
	sa.sa_sigaction = handler;
	sa.sa_flags = SA_SIGINFO;
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	while (1)
		pause();
	return (0);
}
