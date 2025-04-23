#pragma once

#include <cstdint>
#include <vector>

#include <elf.h>

#include "codegen.hpp"

const int ENTRY = 0x40 + 0x38 * 1;

std::vector<uint8_t> generate_file(CodeTriple triple);
