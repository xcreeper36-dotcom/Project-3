import java.nio.file.*;
final class Main {
    public static void main(String[] args) throws Exception {
        if (args.length < 3) throw new IllegalArgumentException("assemble input.csv output.bin [--test]");
        var instructions = Assembler.parse(Path.of(args[1]));
        if (args.length > 3 && args[3].equals("--test")) {
            for (Instruction instruction : instructions) System.out.println(instruction.describe());
        }
    }
}
