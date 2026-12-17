#include "TestSupport.hpp"
#include "../src/Instruction.hpp"
#include "../src/Codec.hpp"

namespace {
using namespace testing;

const std::string binary = "build/test-data/program.bin";

Result assemble(const std::string& path, bool test = false) {
    std::vector<std::string> arguments{"assemble", path, binary};
    if (test) arguments.push_back("--test");
    return launch(arguments);
}

void testParser() {
    const auto program = vm::parse("examples/spec.csv");
    require(!program.empty(), "Empty program");
    Capture output(std::cout);
    vm::printFields(program);
    const auto text = output.text();
    require(text.find("A=31, B=110, C=107") != std::string::npos, "Incorrect LOAD operands");
    require(text.find("A=30, B=7, C=116, D=102, E=229") != std::string::npos, "Incorrect SHR operands");
}

void testOperands() {
    const auto invalid = folder / "invalid.csv";
    for (const auto* line : {"LOAD,32768,0", "LOAD,1,128", "LOAD,1", "LOAD,1,0,", "UNKNOWN,1"}) {
        save(invalid, line);
        failed(assemble(invalid.generic_string()));
    }
    failed(launch({}));
}

void testBytecode() {
    const auto result = assemble("examples/spec.csv", true);
    succeeded(result);
    const vm::Bytes expected{
        0x1f, 0x37, 0xc0, 0x1a, 0xed, 0x0f, 0x00, 0x40, 0x1d,
        0xa7, 0x0e, 0xab, 0x00, 0x00, 0x9e, 0x03, 0xdd, 0x5c, 0x0e
    };
    require(vm::readBinary(binary) == expected, "Machine code differs from specification");
    contains(result, "Bytes: 19");
}

void testDecode() {
    const auto program = vm::parse("examples/spec.csv");
    const auto data = vm::encode(program);
    std::size_t cursor = vm::zero;
    for (const auto& instruction : program) {
        const auto decoded = vm::decode(data, cursor);
        require(decoded.op == instruction.op, "Wrong opcode");
        require(decoded.fields == instruction.fields, "Wrong operands");
    }
    require(cursor == data.size(), "Wrong instruction length");
}

const std::string dump = "build/test-data/dump.json";

void checkDump(const std::string& name, const std::string& start, const std::string& end,
               const std::string& expected) {
    succeeded(assemble("examples/" + name + ".csv"));
    succeeded(launch({"interpret", binary, dump, start, end}));
    require(load(dump, std::ios::in) == expected + "\n", "Wrong memory dump: " + name);
}

void testCopy() {
    checkDump("copy", "200", "202", "[12, 34, 56]");
}

void testInvalidCode() {
    vm::writeBinary(binary, {0x1f});
    failed(launch({"interpret", binary, dump, "0", "0"}));
    succeeded(assemble("examples/copy.csv"));
    failed(launch({"interpret", binary, dump, "202", "200"}));
}

void testAlu() {
    checkDump("alu", "200", "200", "[16]");
}

void testVector1() {
    checkDump("vector1", "100", "106", "[64, 16, 4, 1, 8, 2, 0]");
}

void testVector2() {
    checkDump("vector2", "100", "106", "[0, 0, 0, 0, 0, 0, 0]");
}

void testVector3() {
    checkDump("vector3", "100", "106", "[2047, 32, 255, 1, 24, 42, 2]");
}

}

int main() {
    try {
        std::filesystem::create_directories(testing::folder);
        testing::run(testParser, "parser");
        testing::run(testOperands, "invalid operands");
        testing::run(testBytecode, "bytecode");
        testing::run(testDecode, "decode");
        testing::run(testCopy, "copy");
        testing::run(testInvalidCode, "invalid bytecode");
        testing::run(testAlu, "ALU");
        testing::run(testVector1, "vector 1");
        testing::run(testVector2, "vector 2");
        testing::run(testVector3, "vector 3");
        return EXIT_SUCCESS;
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
