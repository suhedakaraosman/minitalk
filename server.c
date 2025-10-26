#include <signal.h>
#include <unistd.h>

static void	receive_signal(int sig, siginfo_t *info, void *context)
{
	static unsigned char	ch = 0;
	static int				bit = 0;

	(void)context;
	ch = (ch << 1) | (sig == SIGUSR1);
	bit++;
	if (bit == 8)
	{
		write(1, &ch, 1);
		if (ch == '\0')
			write(1, "\n", 1);
		bit = 0;
		ch = 0;
	}
	kill(info->si_pid, SIGUSR1);
}

static void	print_pid(pid_t pid)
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
	struct sigaction	sa;
	pid_t				pid;

	pid = getpid();
	write(1, "Server ready. PID: ", 19);
	print_pid(pid);
	write(1, "\nWaiting for messages...\n", 25);
	sa.sa_sigaction = receive_signal;
	sa.sa_flags = SA_SIGINFO;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	while (1)
		pause();
	return (0);
}
