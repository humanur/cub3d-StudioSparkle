#include <stddef.h>

char	*ft_strrchr(const char *s, int c)
{
	char	*last_found_char;

	last_found_char = 0;
	while (*s)
	{
		if (*s == (char)c)
			last_found_char = (char *)s;
		s++;
	}
	if ((char)c == '\0')
		return ((char *)s);
	return (last_found_char);
}
