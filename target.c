#include <stdio.h>
#include <unistd.h>

void f(pid_t pid, char a, char b, char c) {
	printf("My PID is: %d (0x%x)\n", pid, pid);
	printf("a: %c\n", a);
	printf("b: %c\n", b);
	printf("c: %c\n", c);
	printf("Press any key to continue...\n");
	getchar();
}

int main(int argc, char *argv[])
{
	pid_t pid;
	char a, b, c;

	pid = getpid();
	a = 'a'; // 61
	b = 'b'; // 62
	c = 'c'; // 63

	f(pid, a, b, c);

	return 0;
}
