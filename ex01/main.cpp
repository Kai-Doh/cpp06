#include <iostream>
#include "Serializer.hpp"

int main(void)
{
	Data original;
	original.id    = 42;
	original.name  = "Test Object";
	original.score = 3.14f;

	uintptr_t raw      = Serializer::serialize(&original);
	Data*      restored = Serializer::deserialize(raw);

	std::cout << "Original address : " << &original << std::endl;
	std::cout << "Deserialized ptr : " << restored   << std::endl;
	std::cout << "Pointers match   : " << ((&original == restored) ? "true" : "false") << std::endl;
	std::cout << std::endl;
	std::cout << "id    : " << restored->id    << std::endl;
	std::cout << "name  : " << restored->name  << std::endl;
	std::cout << "score : " << restored->score << std::endl;

	return 0;
}
