// #include <stdio.h>

// int	ft_checkflag(char *str, int *flag_seen)
// {
// 	char	*flags[] = {"simple", "medium", "complex", "adaptive", "bench"};
// 	int		i;

// 	i = 0;
// 	while (flags[i])
// 		if (str == flags[i])
// 		{
//             *flag_seen += 1;
// 			return (1);
// 		}
// 		else
// 			str++;
// 	return (0);
// }

// int	ft_isvalic(char *str, int *flag_seen)
// {
// 	while (*str)
// 	{
// 		if (str[0] == '-' && str[1] == '-')
// 			if(!ft_checkflag(str += 2, flag_seen))
//             {
//                 printf("invalid flag");
//                 break;
//             }
//         if(flag_seen > 2 && )
//         {
//             printf()
//         }
//         str++;
// 	}
// }

// void	ft_dealwithinput(int argc, char **argv)
// {
// 	int	flag_seen;

// 	argv += 1;
// 	flag_seen = 0;
// 	while (argc > 1)
// 	{
// 		ft_isvalic(*argv, &flag_seen);
// 		printf("%s\n", *argv);
// 		argv++;
// 		argc--;
// 	}
// 	return ;
// }

// int	main(int argc, char **argv)
// {
// 	ft_dealwithinput(argc, argv);

// 	return (0);
// }