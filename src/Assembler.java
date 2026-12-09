import java.nio.file.*;
import java.io.IOException;
import java.util.*;
final class Assembler {
    static List<Instruction> parse(Path path) throws IOException {
        List<Instruction> result = new ArrayList<>();
        for (String line : Files.readAllLines(path)) {
            if (!line.isBlank()) result.add(parseLine(line));
        }
        return result;
    }
    static Instruction parseLine(String line) {
        String[] parts = line.split(",", -1);
        Op op = Op.valueOf(parts[0].strip().toUpperCase(Locale.ROOT));
        int[] fields = new int[parts.length - 1];
        for (int i = 0; i < fields.length; i++) fields[i] = Integer.parseInt(parts[i + 1].strip());
        return new Instruction(op, fields);
    }
}
