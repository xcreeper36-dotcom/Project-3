import java.util.StringJoiner;
final class Machine {
    static final int REGISTER_COUNT = 128;
    static final int MEMORY_SIZE = 1 << 23;
    final int[] registers = new int[REGISTER_COUNT];
    final int[] memory = new int[MEMORY_SIZE];
    void run(byte[] code) {
        int pc = 0;
        while (pc < code.length) {
            Instruction instruction = Codec.decode(code, pc);
            execute(instruction);
            pc += instruction.op().size;
        }
    }
    void execute(Instruction instruction) {
        int[] f = instruction.fields();
        switch (instruction.op()) {
            case LOAD -> registers[f[1]] = f[0];
            case READ -> registers[f[1]] = memory[f[0]];
            case WRITE -> memory[f[1]] = registers[f[0]];
            case SHR -> registers[f[1]] = registers[f[2]] >> memory[registers[f[0]] + f[3]];
        }
    }
    String dump(int start, int end) {
        if (start < 0 || end < start || end >= memory.length) throw new IllegalArgumentException("Invalid range");
        StringJoiner json = new StringJoiner(",\n", "{\n", "\n}\n");
        for (int i = start; i <= end; i++) json.add("  \"" + i + "\": " + memory[i]);
        return json.toString();
    }
}
