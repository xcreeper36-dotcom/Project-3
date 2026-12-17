#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <vector>
namespace vm {
using Word = std::uint64_t;
inline constexpr unsigned opcodeBits = 7;
inline constexpr unsigned registerBits = 7;
inline constexpr unsigned addressBits = 23;
inline constexpr unsigned constantBits = 15;
inline constexpr unsigned offsetBits = 9;
inline constexpr unsigned shortBytes = 4;
inline constexpr unsigned longBytes = 5;
inline constexpr unsigned byteBits = 8;
inline constexpr unsigned zero = 0;
inline constexpr unsigned one = 1;
inline constexpr unsigned maxOperands = 4;
enum class Op : Word { load = 31, read = 109, write = 39, shr = 30 };
struct Spec {
    Op op;
    std::string name;
    unsigned bytes;
    std::vector<unsigned> widths;
};
struct Instruction {
    Op op;
    std::array<Word, maxOperands> fields{};
};
const Spec& spec(Op op);
const Spec& spec(const std::string& name);
Word mask(unsigned width);
Word number(const std::string& text);
std::vector<Instruction> parse(const std::string& path);
void printFields(const std::vector<Instruction>& program);
}
