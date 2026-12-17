#include "Machine.hpp"
#include <fstream>
#include <stdexcept>
namespace vm {
void Machine::execute(const Instruction& item) {
    const auto [b, c, d, e] = item.fields;
    switch (item.op) {
        case Op::load: registers.at(c) = static_cast<Cell>(b); break;
        case Op::read: registers.at(c) = memory.at(b); break;
        case Op::write: memory.at(c) = registers.at(b); break;
        case Op::shr: {
            constexpr unsigned cellBits = 32;
            const auto address = static_cast<std::int64_t>(registers.at(b)) + static_cast<std::int64_t>(e);
            const auto count = memory.at(static_cast<Word>(address));
            registers.at(c) = registers.at(d) >> (static_cast<unsigned>(count) % cellBits);
            break;
        }
    }
}
void Machine::run(const Bytes& code) {
    std::size_t cursor = zero;
    while (cursor < code.size()) execute(decode(code, cursor));
}
void Machine::dump(const std::string& path, Word start, Word end) const {
    if (start > end || end >= memorySize) throw std::runtime_error("Invalid dump range");
    std::ofstream out(path);
    out << "[";
    for (Word i = start; i <= end; ++i) {
        if (i != start) out << ", ";
        out << memory.at(i);
    }
    out << "]\n";
    if (!out) throw std::runtime_error("Cannot write dump");
}
}
