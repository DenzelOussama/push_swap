#include <stdio.h>

// in this file i need to check the string given if its valid
// there are 3 ways a string can be given and be valid:
// ex1; 2421 121 2 1 2424 12421 , these params are strings
// ex2: "27832 23782792 38 22832" , one param that holds the numbers
// ex3: 32352 235235 2 32 "71 12 13" 90 7, a combination of the two
// if a - detected the number have to be negative,
if you
	are given-- 2352326 its an error
			// if a -- detected it have to be a valid flag simple meduim complex adapive and bensh
			// flags always at the begining cant be in the middle or end or given params
			// we can have only one algorithme flag cant do simple and adaptive at the same time for example
			// unless we got bensh bensh can go with any algo flag,
			but bensh have to be first always
				//  you cant have any symbole or letter in your given params
				// you cant handle overflow,
				iv a number is bigger /
		smaller than intmax /
		intmin print err and quit
		// you cant have suplicates
		int
		ft_valid_flag(char *str)
	{
		char *flags[] = {"simple", "medium", "complex", "adaptive", "bensh"};
		int i;
		int j;

		i = 0;
		j = 0;
		while (flags[i])
		{
			while (str[j])
			{
				if (str[j] != flag[i][j])
			}
		}
	}

int	main(int argc, char **argv)
{
	int	i;
	int	j;

	i = 1;
	j = 0;
	if (argc < 2)
	{
		printf("enter an argument!");
		return (0);
	}
	while (argv[i])
	{
		if (argv[i][0] == '-' && argv[i][1] == '-')
			if (!ft_valid_flag(argv[i]))
			{
				printf("invalid flag");
				return (0);
			}
		j = 0;
		while (argv[i][j])
		{
			if (argv[i][j] > '9' && argv[i][j] < '0')
			{
				printf("invalid string!");
				return (0);
			}
			j++;
		}
		i++;
	}
	return (0)
}
