package br.dev.mattioli.mininave;

import java.io.DataInputStream;
import java.io.IOException;
import java.io.InputStream;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.util.List;

final class StageMap {
    private static final int FORM = 0x464f524d;
    private static final int FMAP = 0x464d4150;
    private static final int MPHD = 0x4d504844;
    private static final int BODY = 0x424f4459;

    static void read(InputStream source, Flight.Kind kind, List<Flight.Spawn> waves)
            throws IOException {
        DataInputStream input = new DataInputStream(source);
        if (input.readInt() != FORM) throw invalid();
        int remaining = input.readInt();
        if (remaining < 4 || remaining > 1024 * 1024 || input.readInt() != FMAP) throw invalid();

        int columns = 0;
        int rows = 0;
        int blockSize = 0;
        ByteBuffer tiles = null;
        for (remaining -= 4; remaining > 0; ) {
            if (remaining < 8) throw invalid();
            int tag = input.readInt();
            int size = input.readInt();
            int padding = size & 1;
            if (size < 0 || size > remaining - 8 - padding) throw invalid();
            if (tag == MPHD || tag == BODY) {
                byte[] data = new byte[size];
                input.readFully(data);
                ByteBuffer chunk = ByteBuffer.wrap(data).order(ByteOrder.LITTLE_ENDIAN);
                if (tag == BODY) {
                    tiles = chunk;
                } else {
                    if (size < 20 || data[2] != 1 || data[3] != 0) throw invalid();
                    columns = chunk.getShort(4) & 0xffff;
                    rows = chunk.getShort(6) & 0xffff;
                    blockSize = chunk.getShort(18) & 0xffff;
                }
            } else {
                skip(input, size);
            }
            skip(input, padding);
            remaining -= 8 + size + padding;
        }
        if (columns != 16 || rows != 100 || blockSize == 0 ||
                tiles == null || tiles.capacity() != columns * rows * 2) throw invalid();
        for (int row = rows - 1; row >= 0; row--) {
            for (int col = 0; col < columns; col++) {
                int tile = tiles.getShort((row * columns + col) * 2);
                if (tile == 0) continue;
                int sprite = tile / blockSize - 1;
                if (tile < 0 || tile % blockSize != 0 || sprite >= 15) throw invalid();
                float time = 1.2f + (rows - 1 - row) * 0.47f;
                float x = (col + 0.5f) * Flight.WIDTH / columns;
                waves.add(new Flight.Spawn(time, x, sprite, kind));
            }
        }
    }

    private static void skip(DataInputStream input, int bytes) throws IOException {
        while (bytes > 0) {
            int skipped = input.skipBytes(bytes);
            if (skipped == 0) {
                input.readByte();
                skipped = 1;
            }
            bytes -= skipped;
        }
    }

    private static IOException invalid() {
        return new IOException("Mapa da fase inválido.");
    }
}
