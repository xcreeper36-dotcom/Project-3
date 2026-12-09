import java.nio.file.*;
final class Main {
    public static void main(String[] args) throws Exception {
        assemble(args);
    }
    static void assemble(String[] args) throws Exception {
        if (args.length < 3) throw new IllegalArgumentException("assemble input.csv output.bin [--test]");
        var instructions = Assembler.parse(Path.of(args[1]));
        boolean test = args.length > 3 && args[3].equals("--test");
        byte[] bytes = Codec.encodeAll(instructions, test);
        Files.write(Path.of(args[2]), bytes);
        System.out.println("Bytes: " + bytes.length);
    }
}
