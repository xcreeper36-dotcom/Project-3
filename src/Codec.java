import java.io.ByteArrayOutputStream;
import java.util.HexFormat;
final class Codec {
    static final int BYTE_BITS = 8;
    static final int BYTE_MASK = 255;
    static byte[] encode(Instruction instruction) {
        long word = instruction.op().code;
        int shift = Op.OPCODE_BITS;
        for (int i = 0; i < instruction.fields().length; i++) {
            word |= (long) instruction.fields()[i] << shift;
            shift += instruction.op().widths[i];
        }
        byte[] bytes = new byte[instruction.op().size];
        for (int i = 0; i < bytes.length; i++) bytes[i] = (byte) (word >>> (i * BYTE_BITS));
        return bytes;
    }
    static byte[] encodeAll(Iterable<Instruction> instructions, boolean test) {
        var output = new ByteArrayOutputStream();
        for (Instruction instruction : instructions) {
            byte[] bytes = encode(instruction);
            output.writeBytes(bytes);
            if (test) System.out.println(HexFormat.ofDelimiter(", ")
                .withPrefix("0x").withUpperCase().formatHex(bytes));
        }
        return output.toByteArray();
    }
}
