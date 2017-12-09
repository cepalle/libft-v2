#include "libft.h"

int		ft_atoi_only(const char *str, int *er)
{
	int i;
	int n;
	int signe;

	i = 0;
	n = 0;
	signe = 1;
	while (ft_isblank(str[i]))
		i++;
	if (str[i] == '-')
	{
		signe = -1;
		i++;
	}
	else if (str[i] == '+')
		i++;
	while (ft_isdigit(str[i]))
		n = n * 10 + str[i++] - '0';
	if (str[i])
		*er = 1;
	return (n * signe);
}
