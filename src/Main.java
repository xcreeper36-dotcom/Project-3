import java.nio.file.*;
final class Main {
    public static void main(String[] args) throws Exception {
        if (args.length > 0 && args[0].equals("interpret")) interpret(args);
        else assemble(args);
    }
    static void assemble(String[] args) throws Exception {
        if (args.length < 3) throw new IllegalArgumentException("assemble input.csv output.bin [--test]");
        var instructions = Assembler.parse(Path.of(args[1]));
        boolean test = args.length > 3 && args[3].equals("--test");
        byte[] bytes = Codec.encodeAll(instructions, test);
        Files.write(Path.of(args[2]), bytes);
        System.out.println("Bytes: " + bytes.length);
    }
    static void interpret(String[] args) throws Exception {
        if (args.length != 5) throw new IllegalArgumentException("interpret input.bin dump.json start end");
        Machine machine = new Machine();
        machine.run(Files.readAllBytes(Path.of(args[1])));
        String dump = machine.dump(Integer.parseInt(args[3]), Integer.parseInt(args[4]));
        Files.writeString(Path.of(args[2]), dump);
        System.out.print(dump);
    }
}
