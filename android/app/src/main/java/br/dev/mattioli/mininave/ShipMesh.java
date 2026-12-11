package br.dev.mattioli.mininave;

import android.content.res.AssetManager;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.Path;

import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

/** Projeta malhas OBJ em uma câmera ortográfica para manter o campo de jogo em 2D. */
final class ShipMesh {
    private record Face(int a, int b, int c, int color, float nx, float ny, float nz) { }

    private final float[][] points;
    private final Face[] faces;
    private final float[] px, py, depth;
    private final int[] shades;
    private final long[] visible;
    private final Path outline = new Path();
    private final Paint paint = new Paint();

    private ShipMesh(List<float[]> vertices, List<Face> triangles) {
        points = vertices.toArray(new float[0][]);
        faces = triangles.toArray(new Face[0]);
        px = new float[points.length];
        py = new float[points.length];
        depth = new float[points.length];
        shades = new int[faces.length];
        visible = new long[faces.length];
    }

    static Map<String, Integer> palette(AssetManager assets) throws IOException {
        Map<String, Integer> result = new HashMap<>();
        try (BufferedReader reader = reader(assets, "frota.mtl")) {
            String material = "";
            String line;
            while ((line = reader.readLine()) != null) {
                String[] token = line.split("\\s+");
                if (token[0].equals("newmtl")) material = token[1];
                if (token[0].equals("Kd")) {
                    result.put(material, Color.rgb(channel(token[1]), channel(token[2]), channel(token[3])));
                }
            }
        }
        return result;
    }

    static ShipMesh load(AssetManager assets, String file, Map<String, Integer> palette) throws IOException {
        List<float[]> vertices = new ArrayList<>();
        List<Face> triangles = new ArrayList<>();
        try (BufferedReader reader = reader(assets, file + ".obj")) {
            int color = Color.WHITE;
            String line;
            while ((line = reader.readLine()) != null) {
                String[] token = line.split("\\s+");
                switch (token[0]) {
                    case "v" -> vertices.add(new float[]{Float.parseFloat(token[1]),
                            Float.parseFloat(token[2]), Float.parseFloat(token[3])});
                    case "usemtl" -> color = palette.getOrDefault(token[1], Color.WHITE);
                    case "f" -> {
                        int a = Integer.parseInt(token[1]) - 1;
                        int b = Integer.parseInt(token[2]) - 1;
                        int c = Integer.parseInt(token[3]) - 1;
                        triangles.add(face(vertices, a, b, c, color));
                    }
                }
            }
        }
        return new ShipMesh(vertices, triangles);
    }

    private static BufferedReader reader(AssetManager assets, String file) throws IOException {
        return new BufferedReader(new InputStreamReader(assets.open("modelos/" + file), StandardCharsets.UTF_8));
    }

    private static int channel(String value) {
        return Math.round(Float.parseFloat(value) * 255);
    }

    private static Face face(List<float[]> points, int a, int b, int c, int color) {
        float[] p = points.get(a), q = points.get(b), r = points.get(c);
        float ux = q[0]-p[0], uy = q[1]-p[1], uz = q[2]-p[2];
        float vx = r[0]-p[0], vy = r[1]-p[1], vz = r[2]-p[2];
        float nx = uy*vz-uz*vy, ny = uz*vx-ux*vz, nz = ux*vy-uy*vx;
        float length = (float) Math.sqrt(nx*nx+ny*ny+nz*nz);
        return new Face(a, b, c, color, nx/length, ny/length, nz/length);
    }

    void draw(Canvas canvas, float x, float y, float radius, float bank, float bearing, float sunX) {
        float cb = (float) Math.cos(bank), sb = (float) Math.sin(bank);
        float ch = (float) Math.cos(bearing), sh = (float) Math.sin(bearing);
        for (int i = 0; i < points.length; i++) {
            float[] p = points[i];
            float bx = p[0]*cb+p[2]*sb, bz = p[2]*cb-p[0]*sb;
            float wy = bx*sh+p[1]*ch;
            px[i] = x + (bx*ch-p[1]*sh)*radius;
            py[i] = y + (wy*.94f-bz*.34f)*radius;
            depth[i] = wy*.34f+bz*.94f;
        }
        int count = 0;
        for (int i = 0; i < faces.length; i++) {
            Face f = faces[i];
            float bx = f.nx*cb+f.nz*sb, bz = f.nz*cb-f.nx*sb;
            float wy = bx*sh+f.ny*ch;
            if (wy*.34f+bz*.94f <= 0) continue;
            float wx = bx*ch-f.ny*sh;
            float sun = Math.max(0, wx*sunX-wy*.38f+bz*.76f);
            float light = .48f + .61f * sun;
            shades[i] = Color.rgb(shade(Color.red(f.color), light),
                    shade(Color.green(f.color), light), shade(Color.blue(f.color), light));
            int distance = Math.round((depth[f.a]+depth[f.b]+depth[f.c])*65536);
            visible[count++] = ((long) distance << 32) | i;
        }
        Arrays.sort(visible, 0, count);
        for (int i = 0; i < count; i++) {
            int index = (int) visible[i];
            Face f = faces[index];
            paint.setColor(shades[index]);
            outline.rewind();
            outline.moveTo(px[f.a], py[f.a]);
            outline.lineTo(px[f.b], py[f.b]);
            outline.lineTo(px[f.c], py[f.c]);
            outline.close();
            canvas.drawPath(outline, paint);
        }
    }

    private static int shade(int color, float light) {
        return Math.min(255, Math.round(color * light));
    }
}
