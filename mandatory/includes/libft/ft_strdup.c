#include "libft.h"
#include <stdlib.h>

char	*ft_strdup(const char *str)
{
	char	*dup;
	size_t	len;

	len = ft_strlen(str);
	dup = (char *)galloc(len + 1);
	if ((dup) == 0)
		return (0);
	ft_memcpy(dup, str, len);
	dup[len] = '\0';
	return (dup);
}
