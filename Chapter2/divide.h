#ifndef DIVIDE				// The first time we enter this header, the code is executed, but the second time (due to the header divideTwice) not
#define DIVIDE	

int divide(int a, int b)	// It's better not to write functions in headers (but the guards help us even in this extrem case)
{
	return a / b;
}

#endif