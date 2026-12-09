#define _POSIX_C_SOURCE 200809L
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <limits.h>
#include "test_framework.h"

void	run_io_tests(void)
{
	int		fds[2];
	char	buf[128];
	ssize_t	n;
	pid_t	pid;
	int		status;

	ASSERT_EQ_INT(0, pipe(fds));
	ft_putchar_fd('A', fds[1]);
	ft_putstr_fd("bc", fds[1]);
	ft_putendl_fd("def", fds[1]);
	ft_putnbr_fd(0, fds[1]);
	ft_putchar_fd(',', fds[1]);
	ft_putnbr_fd(INT_MIN, fds[1]);
	ft_putchar_fd(',', fds[1]);
	ft_putnbr_fd(INT_MAX, fds[1]);
	close(fds[1]);
	n = read(fds[0], buf, sizeof(buf) - 1);
	close(fds[0]);
	ASSERT_TRUE(n > 0);
	buf[n] = '\0';
	ASSERT_EQ_STR("Abcdef\n0,-2147483648,2147483647", buf);

	ASSERT_EQ_INT(0, pipe(fds));
	fflush(stdout);
	pid = fork();
	ASSERT_TRUE(pid >= 0);
	if (pid == 0)
	{
		char	*p = (char *)malloc(16);

		close(fds[0]);
		dup2(fds[1], STDERR_FILENO);
		close(fds[1]);
		ft_free_print_exit(p, "fatal boom", 42);
	}
	close(fds[1]);
	n = read(fds[0], buf, sizeof(buf) - 1);
	close(fds[0]);
	waitpid(pid, &status, 0);
	ASSERT_TRUE(WIFEXITED(status));
	ASSERT_EQ_INT(42, WEXITSTATUS(status));
	buf[n] = '\0';
	ASSERT_EQ_STR("fatal boom\n", buf);
	printf("[PASS] io\n");
}
