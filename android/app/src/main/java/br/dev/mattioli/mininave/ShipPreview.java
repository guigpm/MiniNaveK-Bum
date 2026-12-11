package br.dev.mattioli.mininave;

import android.annotation.SuppressLint;
import android.content.Context;
import android.graphics.Canvas;
import android.graphics.RectF;
import android.os.SystemClock;
import android.view.View;

@SuppressLint("ViewConstructor") // O menu cria a prévia com a malha já carregada.
final class ShipPreview extends View {
    private static final int RASTER_SIZE = 640;
    private final ShipMesh mesh;
    private final MeshLayer layer = new MeshLayer(RASTER_SIZE, RASTER_SIZE);
    private final RectF destination = new RectF();
    private final float maxSize;
    private final long startedAt = SystemClock.uptimeMillis();

    ShipPreview(Context context, ShipMesh mesh) {
        super(context);
        this.mesh = mesh;
        maxSize = getResources().getDisplayMetrics().density * 224;
        setImportantForAccessibility(IMPORTANT_FOR_ACCESSIBILITY_NO);
    }

    @Override
    protected void onSizeChanged(int width, int height, int oldWidth, int oldHeight) {
        float radius = Math.min(maxSize, Math.min(width, height)) * .5f;
        destination.set(width * .5f - radius, height * .5f - radius,
                width * .5f + radius, height * .5f + radius);
    }

    @Override
    protected void onDraw(Canvas canvas) {
        if (destination.isEmpty()) return;
        float time = (SystemClock.uptimeMillis() - startedAt) / 1000f;
        layer.raster.clear();
        mesh.rasterize(layer.raster, RASTER_SIZE / 2f, RASTER_SIZE / 2f, RASTER_SIZE * .42f,
                .65f * (float) Math.sin(time * .8f), -.22f + .13f * (float) Math.sin(time * .53f), -.42f);
        layer.draw(canvas, destination.left, destination.top, destination.width() / RASTER_SIZE);
        postInvalidateDelayed(32);
    }
}
