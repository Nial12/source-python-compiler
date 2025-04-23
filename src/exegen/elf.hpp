#pragma once

#include <cstdint>
#include <vector>

#include <elf.h>

const int ENTRY = 0x40 + 0x38 * 1;

std::vector<uint8_t> generate_file(std::vector<uint8_t> code);
