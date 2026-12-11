package br.dev.mattioli.mininave;

import android.annotation.SuppressLint;
import android.content.Context;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.graphics.Canvas;
import android.graphics.LinearGradient;
import android.graphics.Paint;
import android.graphics.RectF;
import android.graphics.Shader;
import android.graphics.Typeface;
import android.text.StaticLayout;
import android.text.TextPaint;
import android.view.MotionEvent;
import android.view.View;

import java.io.IOException;
import java.io.InputStream;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.EnumMap;
import java.util.List;
import java.util.Map;
import java.util.Random;
import java.util.function.IntConsumer;

@SuppressLint("ViewConstructor") // Instanciada pela atividade com as dependências do jogo.
final class FlightView extends View {
    private enum Scene { MENU, OPTIONS, WARP, FLIGHT, RESULT }

    private static final int SURFACE = 0xff080d18;
    private static final int LIGHT = 0xfff2f5fb;
    private static final int ACCENT = 0xffffac65;
    private static final float WARP_SECONDS = 1.65f;

    private final TiltInput tilt;
    private final GameAudio audio;
    private final Runnable onResult;
    private final IntConsumer onPhaseComplete;
    private final Flight flight;
    private final StaticLayout bossTransmission;
    private final ShipMesh ship;
    private final Map<Flight.Kind, ShipMesh> opponents = new EnumMap<>(Flight.Kind.class);
    private final Bitmap shot, meteorWall, staticStars, staticWarp, staticExhaust;
    private final Paint sprites = new Paint(Paint.ANTI_ALIAS_FLAG | Paint.FILTER_BITMAP_FLAG);
    private final Paint paint = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final Paint backdrop = new Paint();
    private final LinearGradient[] backgrounds = {
            new LinearGradient(0, 0, 320, 640, 0xff202634, 0xff080911, Shader.TileMode.CLAMP),
            new LinearGradient(0, 0, 320, 640, 0xff131e36, 0xff050812, Shader.TileMode.CLAMP),
            new LinearGradient(340, 0, 0, 640, 0xff26334a, 0xff080b17, Shader.TileMode.CLAMP)
    };
    private final RectF destination = new RectF();
    private final float[][] stars = new float[104][3];
    private Scene scene = Scene.MENU;
    private int effects = 70;
    private float scale = 1;
    private float left, top, clock, warp;
    private long lastFrame;
    private boolean running;
    private ControlMode controls = ControlMode.JOYSTICK;
    private int touchPointer = -1;
    private float touchHorizontal, touchVertical;
    private float joystickX, joystickY, joystickDx, joystickDy, joystickRadius;

    FlightView(Context context, TiltInput tilt, GameAudio audio, IntConsumer onPhaseComplete, Runnable onResult) {
        super(context);
        this.tilt = tilt;
        this.audio = audio;
        this.onPhaseComplete = onPhaseComplete;
        this.onResult = onResult;
        try {
            var assets = context.getAssets();
            var palette = ShipMesh.palette(assets);
            ship = ShipMesh.load(assets, "mininave-1", palette);
            opponents.put(Flight.Kind.FLUX, ShipMesh.load(assets, "flux", palette));
            opponents.put(Flight.Kind.MARCO, ShipMesh.load(assets, "marco", palette));
            opponents.put(Flight.Kind.METEOR, ShipMesh.load(assets, "meteoro", palette));
            opponents.put(Flight.Kind.BOSS, ShipMesh.load(assets, "chefe-2", palette));
            shot = bitmap("sprites/tiro_nave.png");
            meteorWall = legacyTransparency(bitmap("sprites/meteoro1.png"));
            staticStars = bitmap("efeitos/estrelas-estaticas.png");
            staticWarp = bitmap("efeitos/hiper-estatico.png");
            staticExhaust = bitmap("efeitos/propulsao-estatica.png");
            flight = new Flight(Arrays.asList(StageMap.prologue(), loadStage(1), loadStage(2)));
        } catch (IOException error) {
            throw new IllegalStateException("Falha ao carregar os dados do voo.", error);
        }
        paint.setTypeface(Typeface.create("sans-serif-medium", Typeface.NORMAL));
        TextPaint transmissionPaint = new TextPaint(Paint.ANTI_ALIAS_FLAG);
        transmissionPaint.setColor(LIGHT);
        transmissionPaint.setTextSize(17);
        String transmission = context.getString(R.string.boss_transmission);
        bossTransmission = StaticLayout.Builder.obtain(transmission, 0, transmission.length(), transmissionPaint, 276)
                .setLineSpacing(3, 1).setIncludePad(false).build();
        Random random = new Random(42);
        for (float[] star : stars) {
            star[0] = random.nextFloat() * Flight.WIDTH;
            star[1] = random.nextFloat() * Flight.HEIGHT;
            star[2] = random.nextFloat();
        }
    }

    private Bitmap bitmap(String name) throws IOException {
        try (InputStream input = getContext().getAssets().open(name)) {
            Bitmap result = BitmapFactory.decodeStream(input);
            if (result == null) throw new IOException("Imagem inválida: " + name);
            return result;
        }
    }

    private List<Flight.Spawn> loadStage(int phase) throws IOException {
        List<Flight.Spawn> waves = new ArrayList<>();
        loadMap(phase, "Flux.FMP", Flight.Kind.FLUX, waves);
        loadMap(phase, "Marco.FMP", Flight.Kind.MARCO, waves);
        loadMap(phase, "meteoros.FMP", Flight.Kind.METEOR, waves);
        return waves;
    }

    private void loadMap(int phase, String name, Flight.Kind kind, List<Flight.Spawn> waves) throws IOException {
        try (InputStream input = getContext().getAssets().open("fase" + phase + "/" + name)) {
            StageMap.read(input, kind, waves);
        }
    }

    private static Bitmap legacyTransparency(Bitmap bitmap) {
        int width = bitmap.getWidth(), height = bitmap.getHeight();
        int[] pixels = new int[width * height];
        bitmap.getPixels(pixels, 0, width, 0, 0, width, height);
        for (int i = 0; i < pixels.length; i++) {
            if (pixels[i] == 0xffff00ff) pixels[i] = 0;
        }
        return Bitmap.createBitmap(pixels, width, height, Bitmap.Config.ARGB_8888);
    }

    void resume() {
        lastFrame = 0;
        running = true;
        invalidate();
    }

    void pause() {
        running = false;
        stopTouch();
        lastFrame = 0;
    }

    void setEffects(int amount) {
        effects = amount;
        invalidate();
    }

    void setControls(ControlMode mode) {
        controls = mode;
        stopTouch();
    }

    void showMenu(boolean options) {
        scene = options ? Scene.OPTIONS : Scene.MENU;
        stopTouch();
        audio.playTheme(false);
        invalidate();
    }

    void startGame() {
        flight.reset();
        audio.playTheme(true);
        startWarp();
    }

    private void startWarp() {
        stopTouch();
        scene = Scene.WARP;
        warp = 0;
        audio.playWarp();
        invalidate();
    }

    boolean hasResult() {
        return scene == Scene.RESULT;
    }

    int resultTitle() {
        return flight.result == Flight.Result.CLEARED ? R.string.sector_cleared : R.string.game_over;
    }

    int score() {
        return flight.points;
    }

    void positionPauseButton(View button, int size) {
        button.setTranslationX(Math.max(0, Math.min(getWidth() - size, left + 332 * scale - size / 2f)));
        button.setTranslationY(Math.max(0, top + 26.5f * scale - size / 2f));
    }

    private void update(float seconds) {
        clock += seconds;
        if (scene == Scene.WARP) {
            warp += seconds;
            if (warp >= WARP_SECONDS) scene = Scene.FLIGHT;
            return;
        }
        if (scene != Scene.FLIGHT) return;
        int previousShots = flight.shotsFired;
        int previousImpacts = flight.impacts;
        boolean bossWasSpeaking = flight.bossSpeaking();
        float horizontal = controls == ControlMode.SENSORS ? tilt.horizontal : touchHorizontal;
        float vertical = controls == ControlMode.SENSORS ? tilt.vertical : touchVertical;
        flight.step(seconds, horizontal, vertical);
        if (!bossWasSpeaking && flight.bossSpeaking()) stopTouch();
        if (flight.shotsFired != previousShots) audio.fire();
        if (flight.impacts != previousImpacts) audio.impact();
        if (flight.result == Flight.Result.NEXT_PHASE) {
            onPhaseComplete.accept(flight.phase);
            flight.advance();
            startWarp();
        } else if (flight.result != Flight.Result.ACTIVE) {
            if (flight.result == Flight.Result.CLEARED) onPhaseComplete.accept(flight.phase);
            stopTouch();
            scene = Scene.RESULT;
            post(onResult);
        }
    }

    @Override
    protected void onSizeChanged(int width, int height, int oldWidth, int oldHeight) {
        stopTouch();
        scale = Math.min(width / Flight.WIDTH, height / Flight.HEIGHT);
        left = (width - Flight.WIDTH * scale) / 2;
        top = (height - Flight.HEIGHT * scale) / 2;
        joystickRadius = Math.min(48 * getResources().getDisplayMetrics().density, width * .14f);
    }

    @Override
    protected void onDraw(Canvas canvas) {
        if (running) {
            long now = System.nanoTime();
            float seconds = lastFrame == 0 ? 0 : Math.min(.05f, (now - lastFrame) / 1_000_000_000f);
            lastFrame = now;
            update(seconds);
        }

        canvas.drawColor(SURFACE);
        canvas.save();
        canvas.translate(left, top);
        canvas.scale(scale, scale);
        canvas.clipRect(0, 0, Flight.WIDTH, Flight.HEIGHT);
        drawSpace(canvas);
        switch (scene) {
            case MENU, OPTIONS -> {
                if (scene == Scene.MENU) {
                    ship.draw(canvas, 180, 258, 92, .65f * (float) Math.sin(clock * .8f),
                            -.22f + .13f * (float) Math.sin(clock * .53f), -.42f);
                }
            }
            case WARP -> {
                drawShip(canvas);
                drawHud(canvas);
                text(canvas, "HIPERESPAÇO", 180, 291, 27, LIGHT, Paint.Align.CENTER);
                if (flight.phase == 0) {
                    text(canvas, getContext().getString(R.string.prologue_guide), 180, 321, 15, LIGHT, Paint.Align.CENTER);
                }
            }
            case FLIGHT, RESULT -> {
                drawCombat(canvas);
                drawShip(canvas);
                drawHud(canvas);
                if (flight.bossSpeaking()) drawBossTransmission(canvas);
            }
        }
        canvas.restore();
        if (scene == Scene.FLIGHT && controls == ControlMode.JOYSTICK && touchPointer != -1) {
            drawJoystick(canvas);
        }

        if (running && scene != Scene.RESULT) postInvalidateOnAnimation();
    }

    private void drawCombat(Canvas canvas) {
        float sun = sunX();
        for (Flight.Enemy enemy : flight.enemies) {
            Flight.Kind kind = enemy.spawn.kind();
            float bearing = kind == Flight.Kind.METEOR ? flight.elapsed*.62f + enemy.spawn.sprite() : 0;
            float bank = kind == Flight.Kind.FLUX ? enemy.velocityX / 240 : 0;
            float size = kind == Flight.Kind.BOSS ? 46 : kind.radius * 1.18f;
            opponents.get(kind).draw(canvas, enemy.x, enemy.y, size, bank, bearing, sun);
        }
        for (Flight.Shot laser : flight.shots) image(canvas, shot, laser.x, laser.y, 16, 16);
        for (Flight.Shot laser : flight.hostileShots) {
            paint.setColor(0xffff826d);
            canvas.drawRoundRect(laser.x-2, laser.y-8, laser.x+2, laser.y+8, 2, 2, paint);
            paint.setColor(0xffffdac6);
            canvas.drawCircle(laser.x, laser.y+3, 2.1f, paint);
        }
    }

    private float sunX() {
        return -.74f + flight.phase * .28f;
    }

    private void drawSpace(Canvas canvas) {
        boolean menu = scene == Scene.MENU || scene == Scene.OPTIONS;
        boolean hyper = scene == Scene.WARP;
        backdrop.setShader(backgrounds[menu ? 1 : flight.phase]);
        canvas.drawRect(0, 0, Flight.WIDTH, Flight.HEIGHT, backdrop);
        if (effects == 0) {
            image(canvas, hyper ? staticWarp : staticStars, 180, 320, 360, 640);
        } else {
            int count = budget(stars.length);
            for (int i = 0; i < count; i++) {
                float[] star = stars[i];
                float speed = (menu ? 10 : 33) + star[2] * 76;
                if (hyper) speed *= 8;
                float y = (star[1] + clock * speed) % Flight.HEIGHT;
                paint.setColor(star[2] > .66f ? 0xffaad0ed : 0xff516988);
                if (hyper) {
                    float length = 14 + 94 * star[2];
                    paint.setStrokeWidth(.7f + star[2]);
                    canvas.drawLine(star[0], y-length, star[0], y, paint);
                } else {
                    canvas.drawCircle(star[0], y, .55f + star[2] * 1.05f, paint);
                }
            }
        }
        if (menu) return;
        float offset = (flight.elapsed * 90 + warp * 57) % Flight.HEIGHT;
        sprites.setAlpha(100);
        for (int i = -1; i <= 0; i++) {
            float y = offset + i * Flight.HEIGHT + Flight.HEIGHT / 2;
            image(canvas, meteorWall, 7, y, 19, Flight.HEIGHT);
            image(canvas, meteorWall, Flight.WIDTH-7, y, 19, Flight.HEIGHT);
        }
        sprites.setAlpha(255);
    }

    private void drawShip(Canvas canvas) {
        if (flight.shield > 0 && (int) (flight.shield*12) % 2 == 0) return;
        float thrust = scene == Scene.WARP ? 51 : 32;
        if (effects == 0) {
            image(canvas, staticExhaust, flight.x, flight.y + 15 + thrust/2, 19, thrust);
        } else {
            int count = budget(18);
            for (int i = 0; i < count; i++) {
                float age = (clock*3.7f + i/18f) % 1;
                paint.setColor(i % 2 == 0 ? ACCENT : 0xffffe3a3);
                paint.setAlpha((int) ((1-age) * 185));
                float scatter = (i % 5-2)*age*4.4f - flight.bank*age*9;
                canvas.drawCircle(flight.x+scatter, flight.y+12+age*thrust, 1+age*1.8f, paint);
            }
        }
        ship.draw(canvas, flight.x, flight.y, 24, flight.bank * .6f, 0, sunX());
    }

    private int budget(int maximum) {
        return Math.max(1, Math.round(maximum * effects / 100f));
    }

    private void drawHud(Canvas canvas) {
        paint.setColor(0xef080d18);
        canvas.drawRect(0, 0, Flight.WIDTH, 53, paint);
        text(canvas, "FASE " + flight.phase, 14, 32, 14, ACCENT, Paint.Align.LEFT);
        text(canvas, Integer.toString(flight.points), 180, 33, 21, LIGHT, Paint.Align.CENTER);
        for (int i = 0; i < 3; i++) {
            paint.setColor(i < flight.lives ? ACCENT : 0xff394259);
            canvas.drawCircle(250 + 16*i, 27, 4.5f, paint);
        }
        for (Flight.Enemy enemy : flight.enemies) {
            if (enemy.spawn.kind() != Flight.Kind.BOSS) continue;
            paint.setColor(0xff3e4251);
            canvas.drawRect(107, 53, 253, 57, paint);
            paint.setColor(0xffff826d);
            canvas.drawRect(107, 53, 107 + 146f*enemy.strength/Flight.Kind.BOSS.strength, 57, paint);
        }
    }

    private void drawBossTransmission(Canvas canvas) {
        paint.setColor(0xf2111929);
        canvas.drawRoundRect(26, 220, 334, 272 + bossTransmission.getHeight(), 12, 12, paint);
        text(canvas, getContext().getString(R.string.boss_transmission_title), 42, 245, 13, ACCENT, Paint.Align.LEFT);
        canvas.save();
        canvas.translate(42, 257);
        bossTransmission.draw(canvas);
        canvas.restore();
    }

    private void text(Canvas canvas, String value, float x, float y, float size, int color, Paint.Align align) {
        paint.setColor(color);
        paint.setTextSize(size);
        paint.setTextAlign(align);
        canvas.drawText(value, x, y, paint);
    }

    private void image(Canvas canvas, Bitmap bitmap, float x, float y, float width, float height) {
        destination.set(x-width/2, y-height/2, x+width/2, y+height/2);
        canvas.drawBitmap(bitmap, null, destination, sprites);
    }

    private void drawJoystick(Canvas canvas) {
        paint.setColor(0x90a9b6cf);
        canvas.drawCircle(joystickX, joystickY, joystickRadius + 2, paint);
        paint.setColor(0xd21b293f);
        canvas.drawCircle(joystickX, joystickY, joystickRadius, paint);
        paint.setColor(ACCENT);
        canvas.drawCircle(joystickX + joystickDx, joystickY + joystickDy, joystickRadius * .36f, paint);
    }

    private void updateTouch(float x, float y) {
        if (controls == ControlMode.JOYSTICK) {
            float dx = x - joystickX;
            float dy = y - joystickY;
            float distance = (float) Math.hypot(dx, dy);
            float limit = Math.max(joystickRadius, distance);
            touchHorizontal = dx / limit;
            touchVertical = dy / limit;
            joystickDx = touchHorizontal * joystickRadius * .64f;
            joystickDy = touchVertical * joystickRadius * .64f;
        } else {
            touchHorizontal = touchVertical = 0;
            if (x < 0 || x >= getWidth() || y < 0 || y >= getHeight()) return;
            if (y < getHeight() * .15f) touchVertical = -1;
            else if (y >= getHeight() * .85f) touchVertical = 1;
            else touchHorizontal = x < getWidth() * .5f ? -1 : 1;
        }
    }

    private void stopTouch() {
        touchPointer = -1;
        touchHorizontal = touchVertical = joystickDx = joystickDy = 0;
    }

    @Override
    public boolean onTouchEvent(MotionEvent event) {
        if (!running || controls == ControlMode.SENSORS || scene != Scene.FLIGHT
                || joystickRadius <= 0 || flight.bossSpeaking()) return false;
        int index = event.getActionIndex();
        switch (event.getActionMasked()) {
            case MotionEvent.ACTION_DOWN -> {
                touchPointer = event.getPointerId(index);
                joystickX = event.getX(index);
                joystickY = event.getY(index);
                updateTouch(joystickX, joystickY);
            }
            case MotionEvent.ACTION_MOVE -> {
                int pointerIndex = event.findPointerIndex(touchPointer);
                if (pointerIndex >= 0) updateTouch(event.getX(pointerIndex), event.getY(pointerIndex));
            }
            case MotionEvent.ACTION_UP, MotionEvent.ACTION_POINTER_UP -> {
                if (event.getPointerId(index) == touchPointer) {
                    stopTouch();
                    performClick();
                }
            }
            case MotionEvent.ACTION_CANCEL -> stopTouch();
        }
        return true;
    }

    @Override
    public boolean performClick() {
        return super.performClick();
    }
}
