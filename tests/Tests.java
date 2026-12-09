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
    public static void main(String[] args) throws Exception {
        fields();
        System.out.println("Tests passed");
    }
}
