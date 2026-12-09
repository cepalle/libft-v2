#define _POSIX_C_SOURCE 200809L
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include "test_framework.h"

static int	make_temp_fd_with_content(const char *data, size_t len)
{
	char	path[] = "/tmp/libft_gnl_XXXXXX";
	int		fd;
	ssize_t	written;
	size_t	pos;

	fd = mkstemp(path);
	ASSERT_TRUE(fd >= 0);
	unlink(path);
	pos = 0;
	while (pos < len)
	{
		written = write(fd, data + pos, len - pos);
		ASSERT_TRUE(written > 0);
		pos += (size_t)written;
	}
	ASSERT_EQ_INT(0, (int)lseek(fd, 0, SEEK_SET));
	return (fd);
}

static void	test_gnl_basic_and_long(void)
{
	int		fd;
	char	*line;
	char	*huge;

	ASSERT_TRUE(get_next_line(-1) == NULL);
	ASSERT_TRUE(get_next_line(GNL_MAX_FD) == NULL);

	fd = make_temp_fd_with_content("", 0);
	ASSERT_TRUE(get_next_line(fd) == NULL);
	close(fd);

	fd = make_temp_fd_with_content("alpha\n\nbeta", 11);
	line = get_next_line(fd);
	ASSERT_EQ_STR("alpha\n", line);
	free(line);
	line = get_next_line(fd);
	ASSERT_EQ_STR("\n", line);
	free(line);
	line = get_next_line(fd);
	ASSERT_EQ_STR("beta", line);
	free(line);
	ASSERT_TRUE(get_next_line(fd) == NULL);
	close(fd);

	huge = (char *)malloc(12002);
	ASSERT_TRUE(huge != NULL);
	memset(huge, 'Z', 12000);
	huge[12000] = '\n';
	huge[12001] = '\0';
	fd = make_temp_fd_with_content(huge, 12001);
	line = get_next_line(fd);
	ASSERT_EQ_STR(huge, line);
	free(line);
	ASSERT_TRUE(get_next_line(fd) == NULL);
	free(huge);
	close(fd);
}

static void	test_gnl_multi_fd_and_clear(void)
{
	int		fd1;
	int		fd2;
	int		fd3;
	char	*line;

	fd1 = make_temp_fd_with_content("A1\nA2\nA3\n", 9);
	fd2 = make_temp_fd_with_content("B1\nB2\n", 6);
	fd3 = make_temp_fd_with_content("C1\nC2", 5);

	line = get_next_line(fd1);
	ASSERT_EQ_STR("A1\n", line);
	free(line);
	line = get_next_line(fd2);
	ASSERT_EQ_STR("B1\n", line);
	free(line);
	line = get_next_line(fd3);
	ASSERT_EQ_STR("C1\n", line);
	free(line);
	line = get_next_line(fd1);
	ASSERT_EQ_STR("A2\n", line);
	free(line);
	line = get_next_line(fd2);
	ASSERT_EQ_STR("B2\n", line);
	free(line);
	line = get_next_line(fd3);
	ASSERT_EQ_STR("C2", line);
	free(line);

	ASSERT_TRUE(get_next_line(fd2) == NULL);
	ASSERT_TRUE(get_next_line(fd3) == NULL);
	gnl_clear(fd1);
	close(fd1);
	close(fd2);
	close(fd3);
	gnl_clear(-1);
}

void	run_gnl_tests(void)
{
	test_gnl_basic_and_long();
	test_gnl_multi_fd_and_clear();
	printf("[PASS] gnl\n");
}
