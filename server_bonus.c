#include "minitalk_bonus.h"

static void	signal_handler(int sig, siginfo_t *info, void *context)
{
	static unsigned char	current_byte = 0;
	static int				bit_index = 0;

	(void)context;
	if (sig == SIGUSR1)
		current_byte |= (1 << bit_index);
	bit_index++;
	if (bit_index == 8)
	{
		if (current_byte == '\0')
		{
			write(1, "\n", 1);
			kill(info->si_pid, SIGUSR2);
		}
		else
		{
			write(1, &current_byte, 1);
			kill(info->si_pid, SIGUSR1);
		}
		bit_index = 0;
		current_byte = 0;
	}
	else
		kill(info->si_pid, SIGUSR1);
}

static void	display_pid(pid_t pid)
{
	char	buf[20];
	int		len = 0;
	long	tmp = pid;

	if (pid == 0)
		return ;
	while (tmp > 0)
	{
		buf[len++] = (tmp % 10) + '0';
		tmp /= 10;
	}
	while (len--)
		write(1, &buf[len], 1);
}

int	main(void)
{
	struct sigaction	sig_config;
	pid_t				server_pid;

	server_pid = getpid();
	write(1, "Server ready. PID: ", 19);
	display_pid(server_pid);
	write(1, "\nWaiting for messages...\n", 25);
	sig_config.sa_sigaction = signal_handler;
	sig_config.sa_flags = SA_SIGINFO;
	sigemptyset(&sig_config.sa_mask);
	sigaction(SIGUSR1, &sig_config, NULL);
	sigaction(SIGUSR2, &sig_config, NULL);
	while (1)
		pause();
	return (0);
}