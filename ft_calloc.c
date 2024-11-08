#include "libft.h"

void	*ft_calloc(size_t elnum, size_t elsize)
{
	void	*dst;

	dst = malloc(elnum * elsize);
	if (!dst)
		return (NULL);
	ft_bzero(dst, elnum * elsize);
	return (dst);
}
