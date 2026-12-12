#include "libpushswap.h"

ssize_t	ft_newatoi(const char *nptr)
{
	int		sign;
	ssize_t	result;

	result = 0;
	sign = 1;
	while ((*nptr >= 9 && *nptr <= 13) || *nptr == 32)
		nptr++;
	if (*nptr == '-' || *nptr == '+')
	{
		if (*nptr == '-')
			sign = -1;
		nptr++;
	}
	while (*nptr >= '0' && *nptr <= '9')
	{
		result = result * 10 + (*nptr - '0');
		nptr++;
	}
	// hna kanhadliw loverflow
	// if (2147483647 < (result * sign) || (result * sign) < -2147483648)
	// 	return (0);
	return ((ssize_t)(result * sign));
}
