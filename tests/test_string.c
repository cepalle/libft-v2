#include <stdlib.h>
#include <limits.h>
#include "test_framework.h"

static void	test_str_search_cmp(void)
{
	char	buf[10];

	ASSERT_EQ_SIZE(0, ft_strlen(""));
	ASSERT_EQ_SIZE(5, ft_strlen("hello"));
	ASSERT_EQ_SIZE(3, ft_strnlen("hello", 3));
	ASSERT_EQ_SIZE(5, ft_strnlen("hello", 10));

	ASSERT_EQ_SIZE(5, ft_strlcpy(buf, "hello", sizeof(buf)));
	ASSERT_EQ_STR("hello", buf);
	ASSERT_EQ_SIZE(11, ft_strlcpy(buf, "hello world", 4));
	ASSERT_EQ_STR("hel", buf);
	ASSERT_EQ_SIZE(5, ft_strlcpy(buf, "12345", 0));

	ft_strlcpy(buf, "hi", sizeof(buf));
	ASSERT_EQ_SIZE(8, ft_strlcat(buf, " world", sizeof(buf)));
	ASSERT_EQ_STR("hi world", buf);
	ft_strlcpy(buf, "hi", sizeof(buf));
	ASSERT_EQ_SIZE(12, ft_strlcat(buf, "0123456789", 6));
	ASSERT_EQ_STR("hi012", buf);
	memset(buf, 'X', sizeof(buf));
	ASSERT_EQ_SIZE(7, ft_strlcat(buf, "abc", 4));

	ASSERT_EQ_STR("lo", ft_strchr("hello", 'l' + 256) + 1);
	ASSERT_TRUE(ft_strchr("abc", '\0') != NULL);
	ASSERT_EQ_STR("a", ft_strrchr("a", 'a'));
	ASSERT_EQ_STR("\x80z", ft_strrchr("a\x80z", 0x80));
	ASSERT_TRUE(ft_strrchr("abc", 'z') == NULL);

	ASSERT_EQ_STR("barbaz", ft_strnstr("foobarbaz", "bar", 9));
	ASSERT_TRUE(ft_strnstr("foobar", "bar", 5) == NULL);
	ASSERT_EQ_STR("abc", ft_strnstr("abc", "", 0));

	ASSERT_TRUE(ft_strcmp("\x80", "\x7f") > 0);
	ASSERT_EQ_INT(0, ft_strncmp("abc", "abd", 2));
	ASSERT_EQ_INT(0, ft_strncmp("a", "b", 0));
	ASSERT_EQ_INT(1, ft_strequ(NULL, NULL));
	ASSERT_EQ_INT(0, ft_strequ(NULL, ""));
	ASSERT_EQ_INT(1, ft_strnequ(NULL, NULL, 3));
	ASSERT_EQ_INT(0, ft_strnequ("abc", NULL, 3));
	ASSERT_EQ_INT(0, ft_strnequ(NULL, "abc", 3));
}

static char	map_upper_odd(unsigned int idx, char c)
{
	if (idx % 2 == 1 && c >= 'a' && c <= 'z')
		return ((char)(c - 32));
	return (c);
}

static char	map_rot1(char c)
{
	return ((char)(c + 1));
}

static void	test_str_alloc_split_conv(void)
{
	char	unterm[3] = {'a', 'b', 'c'};
	char	*s;
	char	**tab;
	int		val;

	s = ft_strndup(unterm, 2);
	ASSERT_EQ_STR("ab", s);
	ft_strdel(&s);
	ASSERT_TRUE(s == NULL);

	s = ft_substr("hello", 10, 3);
	ASSERT_EQ_STR("", s);
	free(s);
	s = ft_substr("hello", 2, 99);
	ASSERT_EQ_STR("llo", s);
	free(s);

	s = ft_strjoin("foo", "bar");
	ASSERT_EQ_STR("foobar", s);
	free(s);

	s = ft_strtrim("..!!hello world!.", ".!");
	ASSERT_EQ_STR("hello world", s);
	free(s);
	s = ft_strtrim("...", ".");
	ASSERT_EQ_STR("", s);
	free(s);

	s = ft_strmap("abc", map_rot1);
	ASSERT_EQ_STR("bcd", s);
	free(s);
	s = ft_strmapi("abcd", map_upper_odd);
	ASSERT_EQ_STR("aBcD", s);
	free(s);

	tab = ft_split("  one,,two,three ", ',');
	ASSERT_EQ_SIZE(3, ft_lentabchar(tab));
	ASSERT_EQ_STR("  one", tab[0]);
	ASSERT_EQ_STR("two", tab[1]);
	ASSERT_EQ_STR("three ", tab[2]);
	ft_free_tabchar(tab);
	ASSERT_EQ_SIZE(0, ft_lentabchar(NULL));
	tab = ft_split("///", '/');
	ASSERT_EQ_SIZE(0, ft_lentabchar(tab));
	ft_free_tabchar(tab);

	s = ft_itoa(INT_MIN);
	ASSERT_EQ_STR("-2147483648", s);
	free(s);
	s = ft_itoa(0);
	ASSERT_EQ_STR("0", s);
	free(s);

	ASSERT_EQ_INT(INT_MIN, ft_atoi("-2147483648"));
	ASSERT_EQ_INT(INT_MAX, ft_atoi("  +2147483647"));
	ASSERT_EQ_INT(1, ft_atoi_safe(" -2147483648", &val));
	ASSERT_EQ_INT(INT_MIN, val);
	ASSERT_EQ_INT(1, ft_atoi_safe("+2147483647", &val));
	ASSERT_EQ_INT(INT_MAX, val);
	ASSERT_EQ_INT(0, ft_atoi_safe("2147483648", &val));
	ASSERT_EQ_INT(0, ft_atoi_safe("-2147483649", &val));
	ASSERT_EQ_INT(0, ft_atoi_safe("123x", &val));
	ASSERT_EQ_INT(0, ft_atoi_safe("   ", &val));
	ASSERT_EQ_INT(0, ft_atoi_safe("+", &val));
	ASSERT_EQ_INT(0, ft_atoi_safe(NULL, &val));
}

void	run_string_tests(void)
{
	test_str_search_cmp();
	test_str_alloc_split_conv();
	printf("[PASS] string\n");
}
