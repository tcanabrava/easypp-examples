#ifndef _MSC_VER
#error Build this example with --target x86_64-pc-windows-msvc
#endif

#include "sum/sum.hpp"

#include <iostream>
// The MSVC ABI implies a Windows target, so windows.h is always here.
#include <windows.h>

int main()
{
    std::cout << "Windows checksum: " << sum(19, 23) << '\n';
    char module[MAX_PATH];
    if (GetModuleFileNameA(nullptr, module, MAX_PATH) != 0)
    {
        std::cout << "Module: " << module << '\n';
    }
}
