#include "libpushswap.h"

int	main(int argc, char **argv)
{
	char	**result;
	int		i;

	if (argc == 1)
	{
		printf("ERROR:add arguments\n");
		return (0);
	}
	i = 0;
	argv += 1;
	result = ft_split(*argv, ' ');
	while (result[i])
	{
		printf("%s", result[i]);
		i++;
	}
	return (0);
}
