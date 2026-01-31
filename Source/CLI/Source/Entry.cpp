#include "FileSystem.hpp"

#include <iostream>

int main()
{
    using namespace shaderm;

    std::cout << FileSystem::GetExecutableDir() << std::endl;
    return 0;
}