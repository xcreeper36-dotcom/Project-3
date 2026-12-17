#include "Instruction.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
namespace vm {
const std::array specs{
    Spec{Op::load, "LOAD", shortBytes, {constantBits, registerBits}},
    Spec{Op::read, "READ", longBytes, {addressBits, registerBits}},
    Spec{Op::write, "WRITE", longBytes, {registerBits, addressBits}},
    Spec{Op::shr, "SHR", longBytes, {registerBits, registerBits, registerBits, offsetBits}}
};
const Spec& spec(Op op) {
    for (const auto& item : specs) {
        if (item.op == op) return item;
    }
    throw std::runtime_error("Unknown opcode");
}
const Spec& spec(const std::string& name) {
    for (const auto& item : specs) {
        if (item.name == name) return item;
    }
    throw std::runtime_error("Unknown instruction: " + name);
}
Word mask(unsigned width) { return (Word{one} << width) - one; }
Word number(const std::string& text) {
    if (text.empty() || text.find_first_not_of("0123456789") != std::string::npos) {
        throw std::runtime_error("Expected unsigned decimal: " + text);
    }
    return std::stoull(text);
}
Instruction parseLine(const std::string& line) {
    std::istringstream input(line);
    std::string token;
    std::getline(input, token, ',');
    const auto& layout = spec(token);
    Instruction result{layout.op};
    for (unsigned i = zero; i < layout.widths.size(); ++i) {
        if (!std::getline(input, token, ',')) throw std::runtime_error("Missing operand");
        result.fields[i] = number(token);
        if (result.fields[i] > mask(layout.widths[i])) throw std::runtime_error("Operand out of range");
    }
    if (std::getline(input, token, ',') || line.back() == ',') throw std::runtime_error("Extra operand");
    return result;
}
std::vector<Instruction> parse(const std::string& path) {
    std::ifstream input(path);
    if (!input) throw std::runtime_error("Cannot open source");
    std::vector<Instruction> result;
    std::string line;
    while (std::getline(input, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!line.empty()) result.push_back(parseLine(line));
    }
    return result;
}
void printFields(const std::vector<Instruction>& program) {
    for (const auto& item : program) {
        std::cout << "A=" << static_cast<Word>(item.op);
        for (unsigned i = zero; i < spec(item.op).widths.size(); ++i) {
            std::cout << ", " << static_cast<char>('B' + i) << '=' << item.fields[i];
        }
        std::cout << '\n';
    }
}
}
