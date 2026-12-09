#include <stdlib.h>
#include <stdint.h>
#include "test_framework.h"

static void	test_mem_ops(void)
{
	char	buf[16];
	char	dst[16];
	char	ov[16];
	void	*ret;

	ft_memset(buf, 'A', sizeof(buf));
	ASSERT_EQ_INT('A', buf[0]);
	ASSERT_EQ_INT('A', buf[15]);
	ft_bzero(buf + 4, 4);
	ASSERT_EQ_INT(0, buf[4]);
	ASSERT_EQ_INT(0, buf[7]);
	ASSERT_EQ_INT('A', buf[8]);

	ASSERT_TRUE(ft_memcpy(NULL, NULL, 5) == NULL);
	ft_memcpy(dst, "hello\0world", 12);
	ASSERT_EQ_MEM("hello\0world", dst, 12);

	memset(dst, 'X', sizeof(dst));
	ret = ft_memccpy(dst, "abc\x80z", 0x80, 5);
	ASSERT_TRUE(ret == dst + 4);
	ASSERT_EQ_MEM("abc\x80", dst, 4);
	ASSERT_EQ_INT('X', dst[4]);
	ASSERT_TRUE(ft_memccpy(dst, "abcdef", 'z', 6) == NULL);

	memcpy(ov, "0123456789", 11);
	ft_memmove(ov + 2, ov, 6);
	ASSERT_EQ_MEM("0101234589", ov, 10);
	memcpy(ov, "0123456789", 11);
	ft_memmove(ov, ov + 2, 6);
	ASSERT_EQ_MEM("2345676789", ov, 10);
	ASSERT_TRUE(ft_memmove(ov, ov, 5) == ov);

	ASSERT_TRUE(ft_memchr("ab\0c", 'c', 4) != NULL);
	ASSERT_TRUE(ft_memchr("ab\0c", 'c', 3) == NULL);
	ASSERT_TRUE(ft_memcmp("ab\x01", "ab\xff", 3) < 0);
	ASSERT_EQ_INT(0, ft_memcmp("abc", "abd", 2));
}

static void	test_alloc_and_realloc(void)
{
	void			*p;
	unsigned char	*arr;
	size_t			i;

	ASSERT_TRUE(ft_calloc(SIZE_MAX, 2) == NULL);
	p = ft_calloc(0, 16);
	ASSERT_TRUE(p != NULL);
	free(p);

	arr = (unsigned char *)ft_memalloc(8);
	ASSERT_TRUE(arr != NULL);
	for (i = 0; i < 8; i++)
		ASSERT_EQ_INT(0, arr[i]);
	ASSERT_TRUE(ft_memalloc(0) == NULL);

	for (i = 0; i < 8; i++)
		arr[i] = (unsigned char)(i + 1);
	arr = (unsigned char *)ft_realloc(arr, 8, 16);
	ASSERT_TRUE(arr != NULL);
	for (i = 0; i < 8; i++)
		ASSERT_EQ_INT((int)(i + 1), arr[i]);
	for (i = 8; i < 16; i++)
		ASSERT_EQ_INT(0, arr[i]);

	arr = (unsigned char *)ft_realloc(arr, 16, 4);
	ASSERT_TRUE(arr != NULL);
	ASSERT_EQ_INT(4, arr[3]);
	ASSERT_TRUE(ft_realloc(arr, 4, 4) == arr);
	ASSERT_TRUE(ft_realloc(arr, 4, SIZE_MAX) == NULL);
	ASSERT_EQ_INT(4, arr[3]);
	ASSERT_TRUE(ft_realloc(arr, 4, 0) == NULL);
	ASSERT_TRUE(ft_realloc(NULL, 0, 0) == NULL);

	p = ft_realloc(NULL, 0, 12);
	ASSERT_TRUE(p != NULL);
	ft_memdel(&p);
	ASSERT_TRUE(p == NULL);
	ft_memdel(NULL);
}

void	run_memory_tests(void)
{
	test_mem_ops();
	test_alloc_and_realloc();
	printf("[PASS] memory\n");
}
