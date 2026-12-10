#include <stdio.h>
int ft_sjod()
{
    static int count = 0;
    count++;

    return(count);
}

int main()
{

    printf("%d\n",ft_sjod());
    printf("%d\n",ft_sjod());
    printf("%d\n",ft_sjod());
    printf("%d\n",ft_sjod());
    printf("%d\n",ft_sjod());
    printf("%d\n",ft_sjod());
    printf("%d\n",ft_sjod());
}