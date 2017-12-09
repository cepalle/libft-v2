#include <stdlib.h>
#include "libft.h"

void	ft_free_print_exit(void *pt, char *str, int n)
{
	if (pt)
		free(pt);
	if (str)
		ft_printf("%s\n", str);
	exit(n);
}
