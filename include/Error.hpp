#ifndef ERROR_HPP
#define ERROR_HPP

#include <iostream>
#include <stdexcept>
#include <cstdlib>

#define THROW_ERROR(msg) \
    do { std::cerr << msg << std::endl; std::exit(84); } while (0)

#endif
