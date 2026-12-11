package br.dev.mattioli.mininave;

import java.util.Arrays;

/** Resolve a oclusão de cada malha por pixel e compõe malhas na ordem da cena. */
final class MeshRaster {
    final int width, height;
    final int[] colors;
    private final float[] depths;
    int left, top, right, bottom;

    MeshRaster(int width, int height) {
        this.width = width;
        this.height = height;
        colors = new int[width * height];
        depths = new float[colors.length];
        clear();
    }

    void clear() {
        for (int y = top; y < bottom; y++) {
            Arrays.fill(colors, y * width + left, y * width + right, 0);
        }
        left = width;
        top = height;
        right = bottom = 0;
    }

    boolean startMesh(float[] x, float[] y) {
        float minX = x[0], maxX = x[0], minY = y[0], maxY = y[0];
        for (int i = 1; i < x.length; i++) {
            minX = Math.min(minX, x[i]);
            maxX = Math.max(maxX, x[i]);
            minY = Math.min(minY, y[i]);
            maxY = Math.max(maxY, y[i]);
        }
        int meshLeft = Math.max(0, (int) Math.floor(minX) - 1);
        int meshTop = Math.max(0, (int) Math.floor(minY) - 1);
        int meshRight = Math.min(width, (int) Math.ceil(maxX) + 1);
        int meshBottom = Math.min(height, (int) Math.ceil(maxY) + 1);
        if (meshLeft >= meshRight || meshTop >= meshBottom) return false;

        left = Math.min(left, meshLeft);
        top = Math.min(top, meshTop);
        right = Math.max(right, meshRight);
        bottom = Math.max(bottom, meshBottom);
        for (int row = meshTop; row < meshBottom; row++) {
            Arrays.fill(depths, row * width + meshLeft, row * width + meshRight, Float.NEGATIVE_INFINITY);
        }
        return true;
    }

    void triangle(float[] x, float[] y, float[] z, int a, int b, int c, int color) {
        float abX = x[b] - x[a], abY = y[b] - y[a];
        float acX = x[c] - x[a], acY = y[c] - y[a];
        float area = abX * acY - abY * acX;
        if (Math.abs(area) < .001f) return;
        float inverseArea = 1 / area;

        int left = Math.max(0, (int) Math.floor(Math.min(x[a], Math.min(x[b], x[c]))));
        int right = Math.min(width, (int) Math.ceil(Math.max(x[a], Math.max(x[b], x[c]))));
        int top = Math.max(0, (int) Math.floor(Math.min(y[a], Math.min(y[b], y[c]))));
        int bottom = Math.min(height, (int) Math.ceil(Math.max(y[a], Math.max(y[b], y[c]))));
        float depthAB = z[b] - z[a], depthAC = z[c] - z[a];
        for (int row = top; row < bottom; row++) {
            float dy = row + .5f - y[a];
            int index = row * width + left;
            for (int column = left; column < right; column++, index++) {
                float dx = column + .5f - x[a];
                float u = (dx * acY - dy * acX) * inverseArea;
                float v = (abX * dy - abY * dx) * inverseArea;
                // Uma tolerância subpixel mantém as arestas compartilhadas fechadas.
                if (u < -.00001f || v < -.00001f || u + v > 1.00001f) continue;
                float depth = z[a] + u * depthAB + v * depthAC;
                if (depth <= depths[index]) continue;
                depths[index] = depth;
                colors[index] = color;
            }
        }
    }
}
