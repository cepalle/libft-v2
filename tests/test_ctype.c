#include <ctype.h>
#include "test_framework.h"

void	run_ctype_tests(void)
{
	int	c;

	for (c = -1; c <= 255; c++)
	{
		if (c >= 0 && c <= 127)
		{
			ASSERT_EQ_INT(isalpha(c) != 0, ft_isalpha(c));
			ASSERT_EQ_INT(isdigit(c) != 0, ft_isdigit(c));
			ASSERT_EQ_INT(isalnum(c) != 0, ft_isalnum(c));
			ASSERT_EQ_INT(isprint(c) != 0, ft_isprint(c));
			ASSERT_EQ_INT(isspace(c) != 0, ft_isspace(c));
			ASSERT_EQ_INT((c == ' ' || c == '\t'), ft_isblank(c));
		}
		else
		{
			ASSERT_EQ_INT(0, ft_isalpha(c));
			ASSERT_EQ_INT(0, ft_isdigit(c));
			ASSERT_EQ_INT(0, ft_isalnum(c));
			ASSERT_EQ_INT(0, ft_isprint(c));
			ASSERT_EQ_INT(0, ft_isspace(c));
			ASSERT_EQ_INT(0, ft_isblank(c));
		}
		ASSERT_EQ_INT((c >= 0 && c <= 127), ft_isascii(c));
		ASSERT_EQ_INT((c >= 'a' && c <= 'z') ? toupper(c) : c, ft_toupper(c));
		ASSERT_EQ_INT((c >= 'A' && c <= 'Z') ? tolower(c) : c, ft_tolower(c));
	}
	ASSERT_EQ_INT(0, ft_isblank('\n'));
	ASSERT_EQ_INT(1, ft_isspace('\n'));
	ASSERT_EQ_INT(1, ft_isspace('\v'));
	ASSERT_EQ_INT(1, ft_isspace('\f'));
	ASSERT_EQ_INT(1, ft_isspace('\r'));
	printf("[PASS] ctype\n");
}
