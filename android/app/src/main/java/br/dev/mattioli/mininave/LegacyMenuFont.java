package br.dev.mattioli.mininave;

import android.content.res.AssetManager;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.Rect;
import android.graphics.RectF;
import android.text.SpannableString;
import android.text.Spanned;
import android.text.style.ReplacementSpan;

import java.io.IOException;
import java.io.InputStream;

/** Folha histórica com 16×16 células, indexadas pelo código do caractere. */
final class LegacyMenuFont {
    private final Bitmap bitmap;
    private final int cell;
    private final Rect[] glyphs = new Rect[256];
    private final Paint spritePaint = new Paint(Paint.FILTER_BITMAP_FLAG);
    private final RectF destination = new RectF();

    LegacyMenuFont(AssetManager assets, int cell) {
        try (InputStream stream = assets.open("fontes/fonte" + cell + ".png")) {
            bitmap = BitmapFactory.decodeStream(stream);
            if (bitmap == null || bitmap.getWidth() != cell * 16 || bitmap.getHeight() != cell * 16) {
                throw new IOException("Folha de fonte inválida");
            }
        } catch (IOException error) {
            throw new IllegalStateException("Falha ao carregar a fonte do menu", error);
        }
        this.cell = cell;
        int[] pixels = new int[cell * cell];
        for (int i = 0; i < glyphs.length; i++) {
            int x = i % 16 * cell, y = i / 16 * cell;
            bitmap.getPixels(pixels, 0, cell, x, y, cell, cell);
            int left = cell, right = 0;
            for (int j = 0; j < pixels.length; j++) {
                if ((pixels[j] >>> 24) == 0) continue;
                int column = j % cell;
                left = Math.min(left, column);
                right = Math.max(right, column + 1);
            }
            if (right > left) glyphs[i] = new Rect(x + left, y, x + right, y + cell);
        }
    }

    CharSequence style(String text) {
        if (!supports(text)) return text;
        SpannableString result = new SpannableString(text);
        int start = 0;
        for (String line : text.split("\\n", -1)) {
            int end = start + line.length();
            if (start < end) result.setSpan(new BitmapLine(), start, end, Spanned.SPAN_EXCLUSIVE_EXCLUSIVE);
            start = end + 1;
        }
        return result;
    }

    boolean supports(CharSequence text) {
        return text.chars().allMatch(c -> c < glyphs.length);
    }

    void drawCentered(Canvas canvas, CharSequence text, float centerX, float centerY,
                      float textSize, float availableWidth) {
        float units = lineWidth(text, 0, text.length());
        float scale = Math.min(textSize / cell, availableWidth / units);
        drawLine(canvas, text, 0, text.length(), centerX - units * scale / 2,
                centerY - cell * scale / 2, scale);
    }

    private float lineWidth(CharSequence text, int start, int end) {
        float width = 0;
        for (int i = start; i < end; i++) width += advance(text.charAt(i));
        return width;
    }

    private float advance(char character) {
        Rect glyph = glyphs[character];
        return glyph == null ? cell * .38f : glyph.width() + cell * .09f;
    }

    private final class BitmapLine extends ReplacementSpan {
        @Override
        public int getSize(Paint paint, CharSequence text, int start, int end, Paint.FontMetricsInt metrics) {
            return (int) Math.ceil(lineWidth(text, start, end) * paint.getTextSize() / cell);
        }

        @Override
        public void draw(Canvas canvas, CharSequence text, int start, int end, float x,
                         int top, int baseline, int bottom, Paint paint) {
            float size = paint.getTextSize();
            float scale = size / cell;
            float y = baseline + (paint.ascent() + paint.descent() - size) * .5f;
            drawLine(canvas, text, start, end, x, y, scale);
        }
    }

    private void drawLine(Canvas canvas, CharSequence text, int start, int end,
                          float x, float y, float scale) {
        for (int i = start; i < end; i++) {
            char character = text.charAt(i);
            Rect glyph = glyphs[character];
            if (glyph != null) {
                destination.set(x, y, x + glyph.width() * scale, y + cell * scale);
                canvas.drawBitmap(bitmap, glyph, destination, spritePaint);
            }
            x += advance(character) * scale;
        }
    }
}
