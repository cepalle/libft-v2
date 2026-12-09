#define _POSIX_C_SOURCE 200809L
#include <stdarg.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <limits.h>
#include <locale.h>
#include <stdint.h>
#include <wchar.h>
#include "test_framework.h"

static void	read_all_fd(int fd, char *buf, size_t cap, ssize_t *out_len)
{
	size_t	total;
	ssize_t	n;

	total = 0;
	while (total < cap)
	{
		n = read(fd, buf + total, cap - total);
		if (n <= 0)
			break ;
		total += (size_t)n;
	}
	*out_len = (ssize_t)total;
}

static void	check_diff(const char *fmt, ...)
{
	char	exp[8192];
	char	act[8192];
	int		fds[2];
	int		exp_len;
	int		act_len;
	ssize_t	read_len;
	va_list	ap1;
	va_list	ap2;

	va_start(ap1, fmt);
	va_copy(ap2, ap1);
	exp_len = vsnprintf(exp, sizeof(exp), fmt, ap1);
	va_end(ap1);
	ASSERT_TRUE(exp_len >= 0 && exp_len < (int)sizeof(exp));
	ASSERT_EQ_INT(0, pipe(fds));
	act_len = ft_vdprintf(fds[1], fmt, ap2);
	va_end(ap2);
	close(fds[1]);
	read_all_fd(fds[0], act, sizeof(act), &read_len);
	close(fds[0]);
	ASSERT_EQ_INT(exp_len, act_len);
	ASSERT_EQ_INT(exp_len, (int)read_len);
	ASSERT_EQ_MEM(exp, act, (size_t)exp_len);
}

static void	check_raw(const char *exp, int exp_len, const char *fmt, ...)
{
	char	act[512];
	int		fds[2];
	int		act_len;
	ssize_t	read_len;
	va_list	ap;

	ASSERT_EQ_INT(0, pipe(fds));
	va_start(ap, fmt);
	act_len = ft_vdprintf(fds[1], fmt, ap);
	va_end(ap);
	close(fds[1]);
	read_all_fd(fds[0], act, sizeof(act), &read_len);
	close(fds[0]);
	ASSERT_EQ_INT(exp_len, act_len);
	ASSERT_EQ_INT(exp_len, (int)read_len);
	ASSERT_EQ_MEM(exp, act, (size_t)exp_len);
}

static void	test_printf_scalars(void)
{
	int	x;

	x = 7;
	check_diff("hello world");
	check_diff("|%c|%5c|%-5c|%c|", 'A', 'B', 'C', 0);
	check_diff("|%s|%10s|%-10s|%.3s|%10.4s|%-10.4s|",
		"hi", "hi", "hi", "abcdef", "abcdef", "abcdef");
	check_raw("|(nil)|   (nil)|(nil)   |   (nil)|", 34,
		"|%p|%8p|%-8p|%08p|", NULL, NULL, NULL, NULL);
	check_diff("|%p|%.0p|%20p|%-20p|",
		(void *)&x, (void *)&x, (void *)&x, (void *)&x);
	check_diff("|%d|%i|%d|%d|%d|", 0, -42, INT_MIN, INT_MAX, 123456);
	check_diff("|%+d|% d|%+06d|% 06d|%-+8.4d|%.0d|%.0d|",
		0, 0, -42, 42, 42, 0, 42);
	check_diff("|%hhd|%hd|%ld|%lld|%jd|%zd|",
		(signed char)-128, (short)-32768, LONG_MIN, LLONG_MIN,
		(intmax_t)LLONG_MAX, (ssize_t)-99);
	check_diff("|%u|%hhu|%hu|%lu|%llu|%ju|%zu|%.0u|",
		0U, (unsigned char)255, (unsigned short)65535,
		ULONG_MAX, ULLONG_MAX, (uintmax_t)ULLONG_MAX, (size_t)1234, 0U);
	check_diff("|%#o|%#.0o|%#.1o|%#.3o|%#o|%#.0o|%#.2o|%#.3o|%#.5o|%#05o|",
		0U, 0U, 0U, 0U, 42U, 42U, 42U, 42U, 42U, 42U);
	check_diff("|%x|%X|%#x|%#X|%#x|%#010x|%.0x|%.4x|%llx|",
		0U, 0xdeadU, 0U, 0xbeefU, 0xabcU, 0x2aU, 0U, 0x2aU, 0x123456789abcdefULL);
	check_diff("|%%|");
	check_diff("|%*d|%*.*s|%*d|", 6, 42, 8, 3, "abcdef", -6, 42);
}

static void	test_printf_wide_buf_and_errors(void)
{
	char		big[1501];
	char		exact[1025];
	char		out[4096];
	int			fds[2];
	int			saved_stdout;
	int			ret;
	ssize_t		read_len;
	const char	*fmt;

	setlocale(LC_ALL, "C.UTF-8");
	check_raw("|\xe2\x82\xac|  \xe2\x82\xac|\xe2\x82\xac  |", 17,
		"|%lc|%5lc|%-5lc|", (wint_t)0x20AC, (wint_t)0x20AC, (wint_t)0x20AC);
	check_raw("|h\xc3\xa9|  h\xc3\xa9|", 11,
		"|%.3ls|%5ls|", L"h\u00e9llo", L"h\u00e9");
	check_raw("|(null)||", 9, "|%.6s|%.3s|", (char *)NULL, (char *)NULL);
	check_raw("|%|", 3, "|%5%|");

	fmt = "abc%";
	ASSERT_EQ_INT(-1, ft_printf(NULL));
	ASSERT_EQ_INT(-1, ft_dprintf(-1, "abc"));
	ASSERT_EQ_INT(0, pipe(fds));
	ASSERT_EQ_INT(-1, ft_dprintf(fds[1], fmt));
	close(fds[1]);
	read_all_fd(fds[0], out, sizeof(out), &read_len);
	close(fds[0]);
	ASSERT_EQ_INT(3, (int)read_len);
	ASSERT_EQ_MEM("abc", out, 3);

	memset(exact, 'E', 1024);
	exact[1024] = '\0';
	check_diff("%s", exact);
	exact[1023] = '\0';
	check_diff("%s!", exact);

	memset(big, 'K', 1500);
	big[1500] = '\0';
	check_diff("%s-%d-%s", big, 2026, big);

	ASSERT_EQ_INT(0, pipe(fds));
	fflush(stdout);
	saved_stdout = dup(STDOUT_FILENO);
	dup2(fds[1], STDOUT_FILENO);
	close(fds[1]);
	ret = ft_printf("stdout:%d", 99);
	dup2(saved_stdout, STDOUT_FILENO);
	close(saved_stdout);
	read_all_fd(fds[0], out, sizeof(out), &read_len);
	close(fds[0]);
	ASSERT_EQ_INT(9, ret);
	ASSERT_EQ_INT(9, (int)read_len);
	ASSERT_EQ_MEM("stdout:99", out, 9);
}

void	run_printf_tests(void)
{
	test_printf_scalars();
	test_printf_wide_buf_and_errors();
	printf("[PASS] printf\n");
}
