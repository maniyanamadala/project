#include<stdio.h>
#include<unistd.h>
int main()
{
printf("hello");
fflush(stdout);
usleep(500000);
printf("\033[H\033[2J");
return 0;
}

