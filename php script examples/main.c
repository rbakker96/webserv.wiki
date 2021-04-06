#include <unistd.h>
#include <sys/types.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <stdio.h>

int main(void)
{
	int pid = 0;
	int status;
	char* argv[2] = {"practice/hello.php", NULL};

	pid = fork();
	if (pid == 0)
	{
		printf("in child process\n");
		execve(argv[0], argv, NULL);
		exit(1);
	}
	while(wait(&status) > 0);
	return (0);
}
