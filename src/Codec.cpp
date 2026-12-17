#include "Codec.hpp"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <stdexcept>
namespace vm {
Bytes encode(const std::vector<Instruction>& program) {
    Bytes result;
    for (const auto& item : program) {
        const auto& layout = spec(item.op);
        Word word = static_cast<Word>(item.op);
        unsigned shift = opcodeBits;
        for (unsigned i = zero; i < layout.widths.size(); ++i) {
            word |= item.fields[i] << shift;
            shift += layout.widths[i];
        }
        for (unsigned i = zero; i < layout.bytes; ++i) {
            result.push_back(static_cast<std::uint8_t>(word >> (i * byteBits)));
        }
    }
    return result;
}
Instruction decode(const Bytes& bytes, std::size_t& cursor) {
    const auto op = static_cast<Op>(bytes.at(cursor) & mask(opcodeBits));
    const auto& layout = spec(op);
    if (layout.bytes > bytes.size() - cursor) throw std::runtime_error("Truncated instruction");
    Word word = zero;
    for (unsigned i = zero; i < layout.bytes; ++i) {
        word |= Word{bytes[cursor++]} << (i * byteBits);
    }
    Instruction result{op};
    unsigned shift = opcodeBits;
    for (unsigned i = zero; i < layout.widths.size(); ++i) {
        result.fields[i] = (word >> shift) & mask(layout.widths[i]);
        shift += layout.widths[i];
    }
    if (word >> shift) throw std::runtime_error("Nonzero reserved bits");
    return result;
}
void writeBinary(const std::string& path, const Bytes& bytes) {
    std::ofstream out(path, std::ios::binary);
    for (auto byte : bytes) out.put(static_cast<char>(byte));
    if (!out) throw std::runtime_error("Cannot write binary");
}
Bytes readBinary(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw std::runtime_error("Cannot open binary");
    return Bytes(std::istreambuf_iterator<char>(in), {});
}
void printBytes(const Bytes& bytes) {
    constexpr int hexWidth = 2;
    for (auto byte : bytes) {
        std::cout << "0x" << std::uppercase << std::hex << std::setw(hexWidth)
                  << std::setfill('0') << static_cast<unsigned>(byte) << ' ';
    }
    std::cout << std::dec << '\n';
}
}
