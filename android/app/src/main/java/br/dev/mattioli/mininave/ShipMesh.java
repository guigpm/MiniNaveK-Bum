package br.dev.mattioli.mininave;

import android.content.res.AssetManager;
import android.graphics.Color;

import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

/** Projeta malhas OBJ em uma câmera ortográfica para manter o campo de jogo em 2D. */
final class ShipMesh {
    private record Face(int a, int b, int c, int color, float nx, float ny, float nz) { }

    private final float[][] points;
    private final Face[] faces;
    final List<Flight.Mount> thrusters, guns;
    private final float[] px, py, depth;

    private ShipMesh(List<float[]> vertices, List<Face> triangles,
                     List<Flight.Mount> thrusters, List<Flight.Mount> guns) {
        points = vertices.toArray(new float[0][]);
        faces = triangles.toArray(new Face[0]);
        this.thrusters = thrusters;
        this.guns = guns;
        px = new float[points.length];
        py = new float[points.length];
        depth = new float[points.length];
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
        List<Flight.Mount> thrusters = new ArrayList<>();
        List<Flight.Mount> guns = new ArrayList<>();
        try (BufferedReader reader = reader(assets, file + ".obj")) {
            int color = Color.WHITE;
            String group = "";
            String line;
            while ((line = reader.readLine()) != null) {
                String[] token = line.split("\\s+");
                switch (token[0]) {
                    case "v" -> vertices.add(new float[]{Float.parseFloat(token[1]),
                            Float.parseFloat(token[2]), Float.parseFloat(token[3])});
                    case "usemtl" -> color = palette.getOrDefault(token[1], Color.WHITE);
                    case "g" -> group = token[1];
                    case "p" -> {
                        float[] point = vertices.get(Integer.parseInt(token[1]) - 1);
                        var mount = new Flight.Mount(point[0], point[1], point[2]);
                        if (group.equals("propulsao")) thrusters.add(mount);
                        if (group.equals("disparo")) guns.add(mount);
                    }
                    case "f" -> {
                        int a = Integer.parseInt(token[1]) - 1;
                        int b = Integer.parseInt(token[2]) - 1;
                        int c = Integer.parseInt(token[3]) - 1;
                        triangles.add(face(vertices, a, b, c, color));
                    }
                }
            }
        }
        return new ShipMesh(vertices, triangles, thrusters, guns);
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

    void rasterize(MeshRaster raster, float x, float y, float radius, float bank, float bearing, float sunX) {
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
        if (!raster.startMesh(px, py)) return;
        for (Face f : faces) {
            float bx = f.nx*cb+f.nz*sb, bz = f.nz*cb-f.nx*sb;
            float wy = bx*sh+f.ny*ch;
            if (wy*.34f+bz*.94f <= 0) continue;
            float wx = bx*ch-f.ny*sh;
            float sun = Math.max(0, wx*sunX-wy*.38f+bz*.76f);
            float light = .48f + .61f * sun;
            int color = Color.rgb(shade(Color.red(f.color), light),
                    shade(Color.green(f.color), light), shade(Color.blue(f.color), light));
            raster.triangle(px, py, depth, f.a, f.b, f.c, color);
        }
    }

    private static int shade(int color, float light) {
        return Math.min(255, Math.round(color * light));
    }
}
