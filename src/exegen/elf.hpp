#pragma once

#include <cstdint>
#include <vector>

#include <elf.h>

#include "codegen.hpp"

extern int ENTRY;

std::vector<uint8_t> generate_file(CodeTriple triple);
