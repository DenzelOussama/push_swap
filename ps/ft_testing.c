// #include <stdio.h>


// int	ft_checkflag(int argc, char **strs, int *flag_seen)
// {
// 	char	*flags[] = {"simple", "medium", "complex", "adaptive", "bench"};
// 	int		i;

// 	i = 0;
// 	while (flags[i])
// 	{
// 		if (*strs == flags[i])
// 		{
// 			*flag_seen += 1;
// 			return (1);
// 		}
// 		else
// 			strs++;
// 	}
// 	return (0);
// }

// int	main(int argc, char **argv)
// {
// 	int flag_seen = 0;

// 	ft_checkflag(argc, argv, flag_seen);

// 	return (0);
// }