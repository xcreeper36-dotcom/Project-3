import java.nio.file.*;
import java.util.*;
final class Tests {
    static void equal(Object expected, Object actual) {
        if (!Objects.equals(expected, actual)) throw new AssertionError(expected + " != " + actual);
    }
    static void fields() throws Exception {
        var list = Assembler.parse(Path.of("examples/spec.csv"));
        equal(List.of("A=31, B=110, C=107", "A=109, B=31, C=117", "A=39, B=29, C=684",
            "A=30, B=7, C=116, D=102, E=229"), list.stream().map(Instruction::describe).toList());
    }
    static void bytes() throws Exception {
        var list = Assembler.parse(Path.of("examples/spec.csv"));
        String actual = HexFormat.of().formatHex(Codec.encodeAll(list, false));
        equal("1f37c01aed0f00401da70eab00009e03dd5c0e", actual);
    }
    static void copy() throws Exception {
        Machine machine = new Machine();
        machine.run(Codec.encodeAll(Assembler.parse(Path.of("examples/copy.csv")), false));
        equal("[12, 34, 56]", Arrays.toString(Arrays.copyOfRange(machine.memory, 200, 203)));
    }
    static void alu() throws Exception {
        Machine machine = new Machine();
        machine.run(Codec.encodeAll(Assembler.parse(Path.of("examples/alu.csv")), false));
        equal(16, machine.memory[200]);
        machine.registers[0] = -128;
        machine.execute(Assembler.parseLine("SHR,2,3,0,0"));
        equal(-16, machine.registers[3]);
    }
    static void vector(String name, String expected) throws Exception {
        Machine machine = new Machine();
        machine.run(Codec.encodeAll(Assembler.parse(Path.of("examples/" + name + ".csv")), false));
        equal(expected, Arrays.toString(Arrays.copyOfRange(machine.memory, 100, 107)));
    }
    static void vectors() throws Exception {
        vector("vector1", "[64, 16, 4, 1, 8, 2, 0]");
        vector("vector2", "[0, 0, 0, 0, 0, 0, 0]");
        vector("vector3", "[2047, 32, 255, 1, 24, 42, 2]");
    }
    public static void main(String[] args) throws Exception {
        fields();
        vectors();
        alu();
        copy();
        bytes();
        System.out.println("Tests passed");
    }
}
