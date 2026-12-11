package br.dev.mattioli.mininave;

import android.annotation.SuppressLint;
import android.content.Context;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.graphics.Canvas;
import android.graphics.DashPathEffect;
import android.graphics.LinearGradient;
import android.graphics.Paint;
import android.graphics.Rect;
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
    private static final int MESH_SAMPLES = 2;
    private static final int PLAYER_LAYER_RADIUS = 32;

    private final TiltInput tilt;
    private final GameAudio audio;
    private final Runnable onResult;
    private final IntConsumer onPhaseComplete;
    private final Flight flight;
    private final StaticLayout bossTransmission;
    private final ShipMesh[] ships = new ShipMesh[Flight.Ship.values().length];
    private final ShipMesh[] bosses = new ShipMesh[Flight.LAST_PHASE - 1];
    private final Map<Flight.Kind, ShipMesh> opponents = new EnumMap<>(Flight.Kind.class);
    private final MeshLayer enemyLayer = new MeshLayer((int) Flight.WIDTH * MESH_SAMPLES,
            (int) Flight.HEIGHT * MESH_SAMPLES);
    private final MeshLayer playerLayer = new MeshLayer(2 * PLAYER_LAYER_RADIUS * MESH_SAMPLES,
            2 * PLAYER_LAYER_RADIUS * MESH_SAMPLES);
    private final Bitmap meteorWall, staticStars, staticWarp, staticExhaust, beamHeads;
    private final Paint sprites = new Paint(Paint.ANTI_ALIAS_FLAG | Paint.FILTER_BITMAP_FLAG);
    private final Paint paint = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final Paint backdrop = new Paint();
    private final Paint beamPaint = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final DashPathEffect beamWarning = new DashPathEffect(new float[]{8, 7}, 0);
    private final Rect beamFrame = new Rect();
    private final LinearGradient[] backgrounds = {
            new LinearGradient(0, 0, 320, 640, 0xff202634, 0xff080911, Shader.TileMode.CLAMP),
            new LinearGradient(0, 0, 320, 640, 0xff131e36, 0xff050812, Shader.TileMode.CLAMP),
            new LinearGradient(340, 0, 0, 640, 0xff26334a, 0xff080b17, Shader.TileMode.CLAMP),
            new LinearGradient(340, 0, 0, 640, 0xff34304a, 0xff0c0c1b, Shader.TileMode.CLAMP),
            new LinearGradient(0, 0, 340, 640, 0xff3d203e, 0xff15091b, Shader.TileMode.CLAMP),
            new LinearGradient(0, 0, 340, 640, 0xff432841, 0xff1a0b24, Shader.TileMode.CLAMP),
            new LinearGradient(340, 0, 0, 640, 0xff382654, 0xff161126, Shader.TileMode.CLAMP),
            new LinearGradient(0, 0, 320, 640, 0xff123946, 0xff081b25, Shader.TileMode.CLAMP),
            new LinearGradient(340, 0, 0, 640, 0xff204d4b, 0xff081e23, Shader.TileMode.CLAMP)
    };
    private static final float[] SUN_DIRECTIONS = {-.74f, -.46f, -.18f, .13f, .64f, .36f, .10f, -.32f, -.09f};
    private final RectF destination = new RectF();
    private final float[][] stars = new float[104][3];
    private Scene scene = Scene.MENU;
    private int effects = 70;
    private float scale = 1;
    private float left, top, clock, warp;
    private long lastFrame;
    private boolean running;
    private LaserButton laserButton;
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
            List<List<Flight.Mount>> guns = new ArrayList<>();
            for (int i = 0; i < ships.length; i++) {
                ships[i] = ShipMesh.load(assets, "mininave-" + (i + 1), palette);
                if (ships[i].thrusters.size() != 2 || ships[i].guns.size() != Flight.Ship.values()[i].gunCount) {
                    throw new IOException("Pontos de propulsão ou disparo inválidos na MiniNave " + (i + 1));
                }
                guns.add(ships[i].guns);
            }
            for (Flight.Kind kind : Flight.Kind.values()) {
                if (!kind.isBoss()) opponents.put(kind, ShipMesh.load(assets, kind.mesh, palette));
            }
            for (int i = 0; i < bosses.length; i++) {
                bosses[i] = ShipMesh.load(assets, "chefe-" + (i + 2), palette);
            }
            meteorWall = legacyTransparency(bitmap("sprites/meteoro1.png"));
            staticStars = bitmap("efeitos/estrelas-estaticas.png");
            staticWarp = bitmap("efeitos/hiper-estatico.png");
            staticExhaust = bitmap("efeitos/propulsao-estatica.png");
            beamHeads = bitmap("efeitos/cabecas-de-nave.png");
            List<List<Flight.Spawn>> stages = new ArrayList<>();
            stages.add(StageMap.prologue());
            for (int phase = 1; phase <= Flight.LAST_PHASE; phase++) stages.add(loadStage(phase));
            flight = new Flight(stages, guns);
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
        loadMap(phase, Flight.Kind.FLUX, waves);
        for (Flight.Kind kind : StageMap.squadrons(phase)) loadMap(phase, kind, waves);
        loadMap(phase, Flight.Kind.METEOR, waves);
        return waves;
    }

    private void loadMap(int phase, Flight.Kind kind, List<Flight.Spawn> waves) throws IOException {
        try (InputStream input = getContext().getAssets().open("fase" + phase + "/" + kind.map + ".FMP")) {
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

    ShipPreview menuPreview() {
        return new ShipPreview(getContext(), ships[0]);
    }

    void startGame(int initialPhase, boolean invincible) {
        flight.reset(initialPhase, invincible);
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

    int resultTitle(boolean freePlay) {
        if (flight.result != Flight.Result.CLEARED) return R.string.game_over;
        return freePlay ? R.string.free_play_complete : R.string.campaign_cleared;
    }

    int score() {
        return flight.points;
    }

    void positionPauseButton(View button, int size) {
        button.setTranslationX(Math.max(0, Math.min(getWidth() - size, left + 332 * scale - size / 2f)));
        button.setTranslationY(Math.max(0, top + 26.5f * scale - size / 2f));
    }

    void setLaserButton(LaserButton button) {
        laserButton = button;
        updateLaserButton();
    }

    void fireSpecial() {
        if (running && scene == Scene.FLIGHT && flight.fireLaser()) audio.fire();
        updateLaserButton();
    }

    private void updateLaserButton() {
        if (laserButton != null) {
            boolean visible = scene == Scene.FLIGHT && flight.ship() == Flight.Ship.ALIEN;
            laserButton.update(visible, flight.laserUses, flight.laserCharge, flight.laserProgress());
        }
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
            updateLaserButton();
        }

        canvas.drawColor(SURFACE);
        canvas.save();
        canvas.translate(left, top);
        canvas.scale(scale, scale);
        canvas.clipRect(0, 0, Flight.WIDTH, Flight.HEIGHT);
        drawSpace(canvas);
        switch (scene) {
            case MENU, OPTIONS -> { }
            case WARP -> {
                drawShip(canvas);
                drawHud(canvas);
                text(canvas, "HIPERESPAÇO", 180, 291, 27, LIGHT, Paint.Align.CENTER);
                if (flight.phase == 0) {
                    text(canvas, getContext().getString(R.string.prologue_guide), 180, 321, 15, LIGHT, Paint.Align.CENTER);
                } else if (flight.phase == 4 || flight.phase == 7) {
                    text(canvas, getContext().getString(R.string.ship_upgrade, flight.ship().ordinal() + 1),
                            180, 321, 15, LIGHT, Paint.Align.CENTER);
                }
            }
            case FLIGHT, RESULT -> {
                drawCombat(canvas);
                drawSpecials(canvas);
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
        Flight.Enemy finalBoss = null;
        enemyLayer.raster.clear();
        for (Flight.Enemy enemy : flight.enemies) {
            Flight.Kind kind = enemy.spawn.kind();
            float bearing = kind == Flight.Kind.METEOR ? flight.elapsed*.62f + enemy.spawn.sprite() : 0;
            float bank = kind == Flight.Kind.FLUX ? enemy.velocityX / 240 : 0;
            ShipMesh mesh = kind.isBoss() ? bosses[flight.phase - 2] : opponents.get(kind);
            mesh.rasterize(enemyLayer.raster, enemy.x * MESH_SAMPLES, enemy.y * MESH_SAMPLES,
                    kind.radius * 1.18f * MESH_SAMPLES, bank, bearing, sun);
            if (flight.isFinalBoss(enemy)) finalBoss = enemy;
        }
        enemyLayer.draw(canvas, 0, 0, 1f / MESH_SAMPLES);
        if (finalBoss != null) drawFinalBoss(canvas, finalBoss);
        Flight.Ship ship = flight.ship();
        float length = ship.shotLength;
        float radius = ship.shotRadius;
        int glow = switch (ship) {
            case HUMAN -> 0x9b6cdefe;
            case HYBRID -> 0xc441e8a8;
            case ALIEN -> 0xcbad87ff;
        };
        for (Flight.Shot shot : flight.shots) {
            paint.setColor(glow);
            canvas.drawRoundRect(shot.x - radius, shot.y - length, shot.x + radius, shot.y,
                    radius, radius, paint);
            paint.setColor(0xfff1fbff);
            canvas.drawRoundRect(shot.x - .75f, shot.y - length + 1, shot.x + .75f, shot.y - 1,
                    .75f, .75f, paint);
        }
        for (Flight.Shot laser : flight.hostileShots) {
            if (flight.phase >= 7) {
                paint.setColor(flight.phase == 7 ? 0xffb38bff : 0xffff6279);
                canvas.drawCircle(laser.x, laser.y, 5, paint);
                paint.setColor(0xffffece8);
                canvas.drawCircle(laser.x, laser.y, 2.3f, paint);
                continue;
            }
            paint.setColor(0xffff826d);
            canvas.drawRoundRect(laser.x-2, laser.y-8, laser.x+2, laser.y+8, 2, 2, paint);
            paint.setColor(0xffffdac6);
            canvas.drawCircle(laser.x, laser.y+3, 2.1f, paint);
        }
    }

    private void drawFinalBoss(Canvas canvas, Flight.Enemy boss) {
        FinalBossAttack attack = flight.finalBossAttack;
        float health = boss.strength / (float) boss.maxStrength;
        paint.setColor(0xd91a2030);
        canvas.drawRoundRect(80, 60, 280, 66, 3, 3, paint);
        paint.setColor(attack.shielded() ? 0xff89e8ff : 0xffe95e9e);
        canvas.drawRect(80, 60, 80 + 200 * health, 66, paint);
        paint.setColor(SURFACE);
        canvas.drawRect(179, 60, 181, 66, paint);
        if (!attack.shielded()) return;

        paint.setColor(0x4188ddff);
        canvas.drawOval(boss.x - 73, boss.y - 62, boss.x + 73, boss.y + 62, paint);
        paint.setStyle(Paint.Style.STROKE);
        paint.setStrokeWidth(2);
        paint.setColor(0xff83ddff);
        canvas.drawOval(boss.x - 73, boss.y - 62, boss.x + 73, boss.y + 62, paint);
        paint.setStyle(Paint.Style.FILL);

        boolean charging = attack.beam() == Flight.Beam.CHARGING;
        float extension = attack.extension();
        for (FinalBossAttack.Cannon cannon : attack.cannons) {
            float muzzleX = cannon.baseX() + (cannon.muzzleX() - cannon.baseX()) * extension;
            float muzzleY = cannon.baseY() + (cannon.muzzleY() - cannon.baseY()) * extension;
            if (charging) {
                beamPaint.setColor(0xfff791b5);
                beamPaint.setStrokeWidth(2);
                beamPaint.setPathEffect(beamWarning);
                drawCannonRay(canvas, cannon);
                beamPaint.setPathEffect(null);
            } else {
                beamPaint.setColor(0x82ff497e);
                beamPaint.setStrokeWidth(FinalBossAttack.BEAM_RADIUS * 2);
                drawCannonRay(canvas, cannon);
                beamPaint.setColor(0xffffd9ec);
                beamPaint.setStrokeWidth(4);
                drawCannonRay(canvas, cannon);
            }
            beamPaint.setColor(0xff171b2a);
            beamPaint.setStrokeWidth(14);
            canvas.drawLine(cannon.baseX(), cannon.baseY(), muzzleX, muzzleY, beamPaint);
            beamPaint.setColor(0xffa36e9a);
            beamPaint.setStrokeWidth(8);
            canvas.drawLine(cannon.baseX(), cannon.baseY(), muzzleX, muzzleY, beamPaint);
            paint.setColor(charging ? 0xffff9cc5 : 0xffffeff8);
            canvas.drawCircle(muzzleX, muzzleY, 4, paint);
        }
    }

    private void drawCannonRay(Canvas canvas, FinalBossAttack.Cannon cannon) {
        canvas.drawLine(cannon.muzzleX(), cannon.muzzleY(), cannon.endX(), Flight.HEIGHT, beamPaint);
    }

    private void drawSpecials(Canvas canvas) {
        if (flight.bossBeam == Flight.Beam.CHARGING) {
            float x = flight.bossBeamX, y = flight.bossBeamY, radius = Flight.BOSS_BEAM_RADIUS;
            beamPaint.setColor(0x38f19cff);
            canvas.drawRect(x - radius, y, x + radius, Flight.HEIGHT, beamPaint);
            beamPaint.setColor(0xfff5b1ff);
            beamPaint.setPathEffect(beamWarning);
            beamPaint.setStrokeWidth(2);
            canvas.drawLine(x - radius, y, x - radius, Flight.HEIGHT, beamPaint);
            canvas.drawLine(x + radius, y, x + radius, Flight.HEIGHT, beamPaint);
            beamPaint.setPathEffect(null);
            drawBeamHead(canvas, x, y, radius, true, false);
        } else if (flight.bossBeam == Flight.Beam.FIRING) {
            drawBeam(canvas, flight.bossBeamX, flight.bossBeamY, Flight.HEIGHT, Flight.BOSS_BEAM_RADIUS);
        }
        if (flight.laserBurst > 0) drawBeam(canvas, flight.x, flight.y, 0, Flight.LASER_RADIUS);
    }

    private void drawBeam(Canvas canvas, float x, float y, float end, float radius) {
        float flicker = .88f + .12f * (float) Math.sin(clock * 48);
        beamPaint.setColor(0x7db55bff);
        beamPaint.setStrokeWidth(radius * 2.7f);
        canvas.drawLine(x, y, x, end, beamPaint);
        beamPaint.setColor(0xffc28fff);
        beamPaint.setStrokeWidth(radius * 2 * flicker);
        canvas.drawLine(x, y, x, end, beamPaint);
        beamPaint.setColor(0xfffaf0ff);
        beamPaint.setStrokeWidth(radius * .94f);
        canvas.drawLine(x, y, x, end, beamPaint);
        drawBeamHead(canvas, x, y, radius, false, end < y);
    }

    private void drawBeamHead(Canvas canvas, float x, float y, float radius, boolean charging, boolean upsideDown) {
        int column = (int) (clock * 15) % 6;
        int row = charging ? 0 : 1;
        beamFrame.set(column * beamHeads.getWidth() / 6, row * beamHeads.getHeight() / 4,
                (column + 1) * beamHeads.getWidth() / 6, (row + 1) * beamHeads.getHeight() / 4);
        destination.set(x - radius * 1.85f, y - radius * 1.2f, x + radius * 1.85f, y + radius * 1.95f);
        canvas.save();
        if (upsideDown) canvas.scale(1, -1, x, y);
        canvas.drawBitmap(beamHeads, beamFrame, destination, sprites);
        canvas.restore();
    }

    private float sunX() {
        return SUN_DIRECTIONS[flight.phase];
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
        ShipMesh ship = ships[flight.ship().ordinal()];
        playerLayer.raster.clear();
        float center = PLAYER_LAYER_RADIUS * MESH_SAMPLES;
        ship.rasterize(playerLayer.raster, center, center, Flight.SHIP_MESH_RADIUS * MESH_SAMPLES,
                flight.shipBank(), 0, sunX());
        playerLayer.draw(canvas, flight.x - PLAYER_LAYER_RADIUS, flight.y - PLAYER_LAYER_RADIUS,
                1f / MESH_SAMPLES);
        int count = Math.max(2, budget(18));
        for (int side = 0; side < ship.thrusters.size(); side++) {
            Flight.Mount nozzle = ship.thrusters.get(side);
            float x = nozzle.screenX(flight);
            float y = nozzle.screenY(flight);
            if (effects == 0) {
                image(canvas, staticExhaust, x, y + thrust/2, 11, thrust);
                continue;
            }
            for (int i = side; i < count; i += 2) {
                float age = (clock*3.7f + i/(float) count) % 1;
                paint.setColor(i % 4 < 2 ? ACCENT : 0xffffe3a3);
                paint.setAlpha((int) ((1-age) * 185));
                float scatter = (i % 5-2)*age*2.4f - flight.bank*age*9;
                canvas.drawCircle(x+scatter, y+age*thrust, 1+age*1.5f, paint);
            }
        }
    }

    private int budget(int maximum) {
        return Math.max(1, Math.round(maximum * effects / 100f));
    }

    private void drawHud(Canvas canvas) {
        paint.setColor(0xef080d18);
        canvas.drawRect(0, 0, Flight.WIDTH, 53, paint);
        text(canvas, "FASE " + flight.phase, 14, 32, 14, ACCENT, Paint.Align.LEFT);
        text(canvas, Integer.toString(flight.points), 180, 33, 21, LIGHT, Paint.Align.CENTER);
        int maxLives = flight.ship().lives;
        for (int i = 0; i < maxLives; i++) {
            paint.setColor(i < flight.lives ? ACCENT : 0xff394259);
            canvas.drawCircle(282 - 16 * (maxLives - 1 - i), 27, 4.5f, paint);
        }
        for (Flight.Enemy enemy : flight.enemies) {
            if (!enemy.spawn.kind().isBoss()) continue;
            paint.setColor(0xff3e4251);
            canvas.drawRect(107, 53, 253, 57, paint);
            paint.setColor(0xffff826d);
            canvas.drawRect(107, 53, 107 + 146f * enemy.strength / enemy.maxStrength, 57, paint);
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
