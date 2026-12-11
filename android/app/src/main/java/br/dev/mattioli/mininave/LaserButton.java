package br.dev.mattioli.mininave;

import android.content.Context;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.RectF;
import android.graphics.Typeface;
import android.view.MotionEvent;
import android.view.View;
import android.widget.Button;

final class LaserButton extends View {
    private final Paint paint = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final RectF ring = new RectF();
    private int uses = -1;
    private int seconds = -1;
    private float progress;
    private String counter = "";
    private String status = "";

    LaserButton(Context context) {
        super(context);
        setFocusable(true);
        setVisibility(INVISIBLE);
        paint.setTextAlign(Paint.Align.CENTER);
        paint.setTypeface(Typeface.DEFAULT_BOLD);
        paint.setStrokeCap(Paint.Cap.ROUND);
    }

    void update(boolean visible, int uses, float remaining, float progress) {
        int visibility = visible ? VISIBLE : INVISIBLE;
        if (getVisibility() != visibility) setVisibility(visibility);
        if (!visible) return;
        int seconds = (int) Math.ceil(remaining);
        boolean ready = uses > 0 && seconds == 0;
        if (isEnabled() != ready) setEnabled(ready);
        if (this.uses != uses || this.seconds != seconds) {
            this.uses = uses;
            this.seconds = seconds;
            counter = Integer.toString(uses);
            status = seconds > 0 ? getContext().getString(R.string.laser_seconds, seconds)
                    : getContext().getString(ready ? R.string.laser_ready : R.string.laser_empty);
            setContentDescription(getContext().getString(R.string.laser_description, uses, status));
        }
        this.progress = progress;
        invalidate();
    }

    @Override public CharSequence getAccessibilityClassName() {
        return Button.class.getName();
    }

    @Override public boolean onTouchEvent(MotionEvent event) {
        return isEnabled() && super.onTouchEvent(event);
    }

    @Override public boolean performClick() {
        return isEnabled() && super.performClick();
    }

    @Override protected void onDraw(Canvas canvas) {
        float x = getWidth() / 2f, y = getHeight() / 2f;
        float radius = Math.min(x, y);
        paint.setStyle(Paint.Style.FILL);
        paint.setColor(isPressed() ? 0xf32a3151 : 0xed10172b);
        canvas.drawCircle(x, y, radius - 2, paint);

        ring.set(x - radius * .84f, y - radius * .84f, x + radius * .84f, y + radius * .84f);
        paint.setStyle(Paint.Style.STROKE);
        paint.setStrokeWidth(radius * .10f);
        paint.setColor(0xff445373);
        canvas.drawOval(ring, paint);
        if (progress > 0) {
            paint.setColor(isEnabled() ? 0xffe1c7ff : 0xffa8c8ff);
            canvas.drawArc(ring, -90, 360 * progress, false, paint);
        }
        paint.setStyle(Paint.Style.FILL);
        paint.setColor(0xfff5f3ff);
        paint.setTextSize(radius * .82f);
        canvas.drawText(counter, x, y + radius * .07f, paint);
        paint.setColor(0xffbfcfff);
        paint.setTextSize(radius * .31f);
        canvas.drawText(status, x, y + radius * .51f, paint);
    }
}
