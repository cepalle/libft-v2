#include "libft.h"

char * ft_strmap(char const *s, char (*f)(char))
{
    size_t  i;
    size_t  len;
    char    *to_do;

    i = 0;
    len = ft_strlen(s);
    to_do = ft_strnew(len);
    while (i < len)
    {
        to_do[i] = f(s[i]);
        i++;
    }
    return to_do;
}
