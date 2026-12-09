import java.util.StringJoiner;
record Instruction(Op op, int[] fields) {
    Instruction {
        if (fields.length != op.widths.length) throw new IllegalArgumentException("Wrong field count");
        for (int i = 0; i < fields.length; i++) {
            if (fields[i] < 0 || fields[i] >= (1 << op.widths[i])) {
                throw new IllegalArgumentException("Field out of range: " + fields[i]);
            }
        }
    }
    String describe() {
        StringJoiner text = new StringJoiner(", ");
        text.add("A=" + op.code);
        for (int i = 0; i < fields.length; i++) text.add((char) ('B' + i) + "=" + fields[i]);
        return text.toString();
    }
}
