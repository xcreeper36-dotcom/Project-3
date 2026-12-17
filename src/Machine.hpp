#pragma once
#include "Codec.hpp"
namespace vm {
using Cell = std::int32_t;
inline constexpr Word memorySize = Word{one} << addressBits;
inline constexpr Word registerCount = Word{one} << registerBits;
class Machine {
    std::array<Cell, registerCount> registers{};
    std::vector<Cell> memory = std::vector<Cell>(memorySize);
    void execute(const Instruction& item);
public:
    void run(const Bytes& code);
    void dump(const std::string& path, Word start, Word end) const;
};
}
