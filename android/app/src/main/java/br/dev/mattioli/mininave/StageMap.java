package br.dev.mattioli.mininave;

import java.io.DataInputStream;
import java.io.IOException;
import java.io.InputStream;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.util.ArrayList;
import java.util.List;

final class StageMap {
    private static final int FORM = 0x464f524d;
    private static final int FMAP = 0x464d4150;
    private static final int MPHD = 0x4d504844;
    private static final int BODY = 0x424f4459;

    static Flight.Kind[] squadrons(int phase) {
        return switch (phase) {
            case 1, 2 -> new Flight.Kind[]{Flight.Kind.MARCO};
            case 3 -> new Flight.Kind[]{Flight.Kind.CRYWOLVES, Flight.Kind.TIFIZ};
            case 4 -> new Flight.Kind[]{Flight.Kind.DRAKE};
            case 5 -> new Flight.Kind[]{Flight.Kind.DRAKE, Flight.Kind.BIZOROX};
            case 6 -> new Flight.Kind[]{Flight.Kind.PURPLE_REAVENS};
            case 7 -> new Flight.Kind[]{Flight.Kind.PURPLE_REAVENS, Flight.Kind.CHAOS_KNIGHT};
            case 8 -> new Flight.Kind[]{Flight.Kind.CHAOS_KNIGHT, Flight.Kind.AXE};
            default -> throw new IllegalArgumentException("Fase sem esquadrão: " + phase);
        };
    }

    static List<Flight.Spawn> prologue() {
        int[][] lanesByWave = {{2}, {0, 4}, {1, 3}, {0, 1, 2}, {2, 3, 4}, {0, 2, 4}, {1, 2, 4}, {0, 2, 3}};
        List<Flight.Spawn> waves = new ArrayList<>();
        for (int wave = 0; wave < lanesByWave.length; wave++) {
            for (int lane : lanesByWave[wave]) {
                float time = 1f + wave * 2.2f;
                float x = (lane + .5f) * Flight.WIDTH / 5;
                waves.add(new Flight.Spawn(time, x, (wave + lane) % 3, Flight.Kind.METEOR));
            }
        }
        waves.add(new Flight.Spawn(5.4f, 268, 0, Flight.Kind.METEOR));
        waves.add(new Flight.Spawn(11.4f, 92, 2, Flight.Kind.METEOR));
        return waves;
    }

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
