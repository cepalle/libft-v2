#include <stdlib.h>

void    *ft_memalloc(size_t size) {
    char    *to_do;
    size_t  i;

    if (!(to_do = (char *)malloc(size)))
        return NULL;
    i = 0;
    while (i < size)
    {
        to_do[i] = 0;
        i++;
    }
    return (to_do);
}
