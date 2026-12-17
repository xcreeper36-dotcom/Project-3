#include "TestSupport.hpp"
#include "../src/Instruction.hpp"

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

void testParserCli() {
    const auto result = assemble("examples/spec.csv", true);
    succeeded(result);
    contains(result, "A=31, B=110, C=107");
    contains(result, "A=30, B=7, C=116, D=102, E=229");
}

}

int main() {
    try {
        std::filesystem::create_directories(testing::folder);
        testing::run(testParser, "parser");
        testing::run(testOperands, "invalid operands");
        testing::run(testParserCli, "assembler output");
        return EXIT_SUCCESS;
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
