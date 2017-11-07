int     ft_strcmp(const char *s1, const char *s2)
{
    while (*s1 && *s1==*s2)
    {
        s1++;
        s2++;
    }
    return (unsigned)(*s1) - (unsigned)(*s2);
}