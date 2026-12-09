enum Op {
    LOAD(31, 4, new int[]{15, 7}), READ(109, 5, new int[]{23, 7}),
    WRITE(39, 5, new int[]{7, 23}), SHR(30, 5, new int[]{7, 7, 7, 9});
    static final int OPCODE_BITS = 7;
    final int code;
    final int size;
    final int[] widths;
    Op(int code, int size, int[] widths) {
        this.code = code;
        this.size = size;
        this.widths = widths;
    }
    static Op fromCode(int code) {
        for (Op op : values()) {
            if (op.code == code) return op;
        }
        throw new IllegalArgumentException("Unknown opcode: " + code);
    }
}
