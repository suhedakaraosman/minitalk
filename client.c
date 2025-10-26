#include <signal.h>
#include <unistd.h>
#include <stdlib.h>

static volatile sig_atomic_t	g_confirm = 0;

static void	handle_ack(int sig)
{
	if (sig == SIGUSR1)
		g_confirm = 1;
	else if (sig == SIGUSR2)
	{
		write(1, "Message delivered.\n", 19);
		exit(0);
	}
}

static void	send_char(pid_t pid, unsigned char c)
{
	int	bit;

	bit = 7;
	while (bit >= 0)
	{
		if ((c >> bit) & 1)
			kill(pid, SIGUSR1);
		else
			kill(pid, SIGUSR2);
		bit--;
		while (!g_confirm)
			pause();
		g_confirm = 0;
		usleep(100);
	}
}

static int	ft_atoi(const char *str)
{
	int	i;
	int	res;

	i = 0;
	res = 0;
	while (str[i] >= '0' && str[i] <= '9')
		res = res * 10 + (str[i++] - '0');
	return (res);
}

int	main(int ac, char **av)
{
	struct sigaction	sa;
	pid_t				server_pid;
	int					i;

	if (ac != 3)
	{
		write(1, "Usage: ./client <server_pid> <message>\n", 39);
		return (1);
	}
	server_pid = ft_atoi(av[1]);
	sa.sa_handler = handle_ack;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	i = 0;
	while (av[2][i])
		send_char(server_pid, av[2][i++]);
	send_char(server_pid, '\0');
	return (0);
}
