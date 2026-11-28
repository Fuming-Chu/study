#include <iostream>
#include <pthread.h>
#include <unistd.h>
#include <sys/types.h>
#include <ctime>

int val = 10;

// new thread
void *threadStart(void *args)
{
	while (true)
	{
		sleep(1);
		std::cout << "new ... pid: " << getpid() << "  " << val << "  &val: " << &val << std::endl;
	}
}

int main()
{
	pthread_t tid1;
	pthread_create(&tid1, nullptr, threadStart, (void *)"thread - new");

	pthread_t tid2;
	pthread_create(&tid2, nullptr, threadStart, (void *)"thread - new");

	pthread_t tid3;
	pthread_create(&tid3, nullptr, threadStart, (void *)"thread - new");

	// main progress
	while (true)
	{
		std::cout << "main ... pid: " << getpid() << "  " << val << "  &val: " << &val << std::endl;
		val++;
		sleep(1);

	}

	return 0;
}
