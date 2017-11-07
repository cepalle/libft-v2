#include "libft.h"

char    *ft_strsub(char const *s, unsigned int start, size_t len)
{
    char *to_do;

    if (!(to_do = ft_strnew(len)))
        return NULL;
    s += start;
    ft_strncpy(to_do, s, len);
    return to_do;
}