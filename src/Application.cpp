#include "Application.hpp"
#include "Machine.hpp"
#include "Codec.hpp"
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
constexpr int startIndex = 4;
constexpr int endIndex = 5;
constexpr int interpretCount = 6;
void interpret(int argc, char** argv) {
    if (argc != interpretCount) throw std::runtime_error("Invalid interpret arguments");
    vm::Machine machine;
    machine.run(vm::readBinary(argv[inputIndex]));
    machine.dump(argv[outputIndex], vm::number(argv[startIndex]), vm::number(argv[endIndex]));
}
void assemble(int argc, char** argv) {
    if (argc != assembleCount && argc != testCount) throw std::runtime_error("Invalid assemble arguments");
    const bool test = argc == testCount;
    if (test && std::string(argv[testIndex]) != "--test") throw std::runtime_error("Unknown option");
    const auto program = vm::parse(argv[inputIndex]);
    const auto bytes = vm::encode(program);
    vm::writeBinary(argv[outputIndex], bytes);
    std::cout << "Bytes: " << bytes.size() << '\n';
    if (test) vm::printBytes(bytes);
}
}
int application(int argc, char** argv) {
    try {
        if (argc <= commandIndex) throw std::runtime_error("Expected command");
        const std::string command = argv[commandIndex];
        if (command == "assemble") assemble(argc, argv);
        else if (command == "interpret") interpret(argc, argv);
        else throw std::runtime_error("Unknown command");
        return success;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return failure;
    }
}
