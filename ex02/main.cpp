#include <iostream>
#include "Base.hpp"

Base* generate(void);
void identify(Base* p);
void identify(Base& p);

int main(void)
{
	for (int i = 0; i < 5; ++i)
	{
		Base* p = generate();
		std::cout << "pointer: ";
		identify(p);
		std::cout << "reference: ";
		identify(*p);
		delete p;
	}
	return 0;
}
