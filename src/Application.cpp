#include "Application.hpp"
#include "Instruction.hpp"
#include <iostream>
#include <stdexcept>
#include <string>
namespace {
constexpr int commandIndex = 1;
constexpr int inputIndex = 2;
constexpr int outputIndex = 3;
constexpr int testIndex = 4;
constexpr int assembleCount = 4;
constexpr int testCount = 5;
constexpr int success = 0;
constexpr int failure = 1;
void assemble(int argc, char** argv) {
    if (argc != assembleCount && argc != testCount) throw std::runtime_error("Invalid assemble arguments");
    const bool test = argc == testCount;
    if (test && std::string(argv[testIndex]) != "--test") throw std::runtime_error("Unknown option");
    const auto program = vm::parse(argv[inputIndex]);
    if (test) vm::printFields(program);
}
}
int application(int argc, char** argv) {
    try {
        if (argc <= commandIndex) throw std::runtime_error("Expected command");
        const std::string command = argv[commandIndex];
        if (command == "assemble") assemble(argc, argv);
        
        else throw std::runtime_error("Unknown command");
        return success;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return failure;
    }
}
