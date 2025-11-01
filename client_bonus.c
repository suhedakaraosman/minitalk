#include "minitalk_bonus.h"

static volatile sig_atomic_t	g_ack_received = 0;

static void	ack_handler(int sig)
{
	if (sig == SIGUSR1)
		g_ack_received = 1;
	else if (sig == SIGUSR2)
	{
		write(1, "Message delivered.\n", 19);
		exit(0);
	}
}

static void	send_byte_as_bits(pid_t pid, unsigned char byte_to_send)
{
	int	bit_index;

	bit_index = 0;
	while (bit_index <= 7)
	{
		g_ack_received = 0;
		if ((byte_to_send >> bit_index) & 1)
			kill(pid, SIGUSR1);
		else
			kill(pid, SIGUSR2);
		bit_index++;
		while (!g_ack_received)
			pause();
	}
}

static int	simple_atoi(const char *str)
{
	int	index;
	int	result;

	index = 0;
	result = 0;
	while (str[index] >= '0' && str[index] <= '9')
		result = result * 10 + (str[index++] - '0');
	return (result);
}

int	main(int ac, char **av)
{
	struct sigaction	sig_config;
	pid_t				server_pid;
	int					char_index;

	if (ac != 3)
	{
		write(1, "Usage: ./client <server_pid> <message>\n", 39);
		return (1);
	}
	server_pid = simple_atoi(av[1]);
	sig_config.sa_handler = ack_handler;
	sigemptyset(&sig_config.sa_mask);
	sig_config.sa_flags = 0;
	sigaction(SIGUSR1, &sig_config, NULL);
	sigaction(SIGUSR2, &sig_config, NULL);
	char_index = 0;
	while (av[2][char_index])
		send_byte_as_bits(server_pid, av[2][char_index++]);
	send_byte_as_bits(server_pid, '\0');
	while (1)
		pause();
	return (0);
}