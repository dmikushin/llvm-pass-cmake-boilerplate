#include <iostream>
#include <string>

std::string FLOPCounterPassVersion();

int main()
{
	std::cout << "#define VERSION " << FLOPCounterPassVersion() << std::endl;
}
