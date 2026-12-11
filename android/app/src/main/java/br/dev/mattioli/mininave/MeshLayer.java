package br.dev.mattioli.mininave;

import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.Rect;
import android.graphics.RectF;

final class MeshLayer {
    final MeshRaster raster;
    private final Bitmap bitmap;
    private final Paint paint = new Paint(Paint.FILTER_BITMAP_FLAG);
    private final Rect source = new Rect();
    private final RectF destination = new RectF();

    MeshLayer(int width, int height) {
        raster = new MeshRaster(width, height);
        bitmap = Bitmap.createBitmap(width, height, Bitmap.Config.ARGB_8888);
    }

    void draw(Canvas canvas, float x, float y, float scale) {
        int left = raster.left, top = raster.top, right = raster.right, bottom = raster.bottom;
        if (left >= right || top >= bottom) return;
        bitmap.setPixels(raster.colors, top * raster.width + left, raster.width,
                left, top, right - left, bottom - top);
        source.set(left, top, right, bottom);
        destination.set(x + left * scale, y + top * scale, x + right * scale, y + bottom * scale);
        canvas.drawBitmap(bitmap, source, destination, paint);
    }
}
