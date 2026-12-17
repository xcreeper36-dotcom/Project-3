#pragma once
#include "Instruction.hpp"
namespace vm {
using Bytes = std::vector<std::uint8_t>;
Bytes encode(const std::vector<Instruction>& program);
Instruction decode(const Bytes& bytes, std::size_t& cursor);
void writeBinary(const std::string& path, const Bytes& bytes);
Bytes readBinary(const std::string& path);
void printBytes(const Bytes& bytes);
}
