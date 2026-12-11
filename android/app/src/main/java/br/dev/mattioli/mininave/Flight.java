package br.dev.mattioli.mininave;

import java.util.ArrayList;
import java.util.Comparator;
import java.util.List;

final class Flight {
    static final float WIDTH = 360;
    static final float HEIGHT = 640;
    static final float SHIP_RADIUS = 16;
    private static final float SHOT_INTERVAL = 0.18f;
    private static final float SHIP_SPEED = 270;
    private static final float BOSS_INTRO_SECONDS = 5.5f;
    private static final float BOSS_ENTRY_Y = 115;

    enum Result { ACTIVE, LOST, NEXT_PHASE, CLEARED }

    enum Kind {
        FLUX(132, 13, 1, 100),
        MARCO(105, 15, 2, 150),
        METEOR(145, 15, 3, 50),
        BOSS(79, 38, 36, 1500);

        final float speed;
        final float radius;
        final int strength;
        final int points;

        Kind(float speed, float radius, int strength, int points) {
            this.speed = speed;
            this.radius = radius;
            this.strength = strength;
            this.points = points;
        }
    }

    record Spawn(float time, float x, int sprite, Kind kind) {}

    static final class Enemy {
        final Spawn spawn;
        float x;
        float y = -24;
        float velocityX;
        int strength;

        Enemy(Spawn spawn) {
            this.spawn = spawn;
            x = spawn.x();
            strength = spawn.kind().strength;
        }
    }

    static final class Shot {
        final float x;
        float y;

        Shot(float x, float y) {
            this.x = x;
            this.y = y;
        }
    }

    final List<Enemy> enemies = new ArrayList<>();
    final List<Shot> shots = new ArrayList<>();
    final List<Shot> hostileShots = new ArrayList<>();
    private final List<List<Spawn>> stages;
    private List<Spawn> waves;
    float x, y, bank, elapsed, shield;
    int points, lives, phase, shotsFired, impacts;
    Result result;
    private int nextWave;
    private float shotTime;
    private int bossBurst;
    private float bossShotTime;
    private boolean bossArrived;
    private float bossIntroRemaining;

    Flight(List<List<Spawn>> spawns) {
        stages = new ArrayList<>(spawns);
        for (List<Spawn> stage : stages) stage.sort(Comparator.comparingDouble(Spawn::time));
        reset();
    }

    void reset() {
        lives = 3;
        points = 0;
        shotsFired = impacts = 0;
        phase = 0;
        startPhase();
    }

    void advance() {
        if (result != Result.NEXT_PHASE) return;
        phase++;
        startPhase();
    }

    private void startPhase() {
        waves = stages.get(phase);
        enemies.clear();
        shots.clear();
        hostileShots.clear();
        x = WIDTH / 2;
        y = HEIGHT - 84;
        bank = elapsed = shield = shotTime = bossShotTime = bossIntroRemaining = 0;
        nextWave = bossBurst = 0;
        bossArrived = false;
        result = Result.ACTIVE;
    }

    void step(float seconds, float horizontal, float vertical) {
        if (result != Result.ACTIVE) return;
        if (bossSpeaking()) {
            Enemy boss = enemies.get(0);
            boss.y = Math.min(BOSS_ENTRY_Y, boss.y + Kind.BOSS.speed * seconds);
            bossIntroRemaining = Math.max(0, bossIntroRemaining - seconds);
            return;
        }
        elapsed += seconds;
        shield = Math.max(0, shield - seconds);
        x = clamp(x + horizontal * SHIP_SPEED * seconds, SHIP_RADIUS, WIDTH - SHIP_RADIUS);
        y = clamp(y + vertical * SHIP_SPEED * seconds, 83, HEIGHT - 30);
        bank += (horizontal - bank) * Math.min(1, seconds * 10);

        shotTime -= seconds;
        if (shotTime <= 0) {
            shots.add(new Shot(x, y - SHIP_RADIUS));
            shotsFired++;
            shotTime += SHOT_INTERVAL;
        }
        while (nextWave < waves.size() && elapsed >= waves.get(nextWave).time()) {
            enemies.add(new Enemy(waves.get(nextWave++)));
        }
        moveEnemies(seconds);
        moveShots(seconds);
        moveHostileShots(seconds);
        if (lives == 0) result = Result.LOST;
        else if (nextWave == waves.size() && enemies.isEmpty()) {
            if (phase < 2) {
                result = Result.NEXT_PHASE;
            } else if (bossArrived) {
                result = Result.CLEARED;
            } else {
                shots.clear();
                Enemy boss = new Enemy(new Spawn(elapsed, WIDTH / 2, 0, Kind.BOSS));
                boss.velocityX = Kind.BOSS.speed;
                enemies.add(boss);
                bossArrived = true;
                bossIntroRemaining = BOSS_INTRO_SECONDS;
            }
        }
    }

    boolean bossSpeaking() {
        return bossIntroRemaining > 0;
    }

    private void moveEnemies(float seconds) {
        for (int i = enemies.size() - 1; i >= 0; i--) {
            Enemy enemy = enemies.get(i);
            Kind kind = enemy.spawn.kind();
            switch (kind) {
                case FLUX -> {
                    enemy.velocityX = clamp(enemy.velocityX + clamp(x - enemy.x, -80, 80)
                            * 2 * seconds, -86, 86);
                    enemy.x += enemy.velocityX * seconds;
                    enemy.y += (kind.speed + clamp((y - enemy.y) * .27f, -26, 35)) * seconds;
                }
                case MARCO -> {
                    float cycle = elapsed * .95f % 1;
                    enemy.x = enemy.spawn.x() + 17 * (4 * Math.abs(cycle - .5f) - 1);
                    enemy.y += kind.speed * seconds;
                }
                case METEOR -> {
                    enemy.x += (enemy.spawn.sprite() % 3 - 1) * 16 * seconds;
                    enemy.y += kind.speed * seconds;
                }
                case BOSS -> moveBoss(enemy, seconds);
            }
            enemy.x = clamp(enemy.x, kind.radius, WIDTH - kind.radius);
            if (enemy.y > HEIGHT + 24) {
                enemies.remove(i);
            } else if (shield == 0 && near(x, y, enemy.x, enemy.y, SHIP_RADIUS + kind.radius)) {
                damage();
                if (kind != Kind.BOSS) enemies.remove(i);
            }
        }
    }

    private void moveShots(float seconds) {
        for (int i = shots.size() - 1; i >= 0; i--) {
            Shot shot = shots.get(i);
            shot.y -= 525 * seconds;
            if (shot.y < -10) {
                shots.remove(i);
                continue;
            }
            for (int j = enemies.size() - 1; j >= 0; j--) {
                Enemy enemy = enemies.get(j);
                if (!near(shot.x, shot.y, enemy.x, enemy.y, enemy.spawn.kind().radius + 5)) continue;
                if (--enemy.strength == 0) {
                    points += enemy.spawn.kind().points;
                    enemies.remove(j);
                    impacts++;
                }
                shots.remove(i);
                break;
            }
        }
    }

    private void moveBoss(Enemy boss, float seconds) {
        boss.x += boss.velocityX * seconds;
        if (boss.x < 64 || boss.x > WIDTH - 64) {
            boss.x = clamp(boss.x, 64, WIDTH - 64);
            boss.velocityX = -boss.velocityX;
        }
        bossShotTime -= seconds;
        if (bossShotTime <= 0) {
            float side = bossBurst % 2 == 0 ? -1 : 1;
            hostileShots.add(new Shot(boss.x + side * 26, boss.y + 28));
            bossBurst = (bossBurst + 1) % 6;
            bossShotTime = bossBurst == 0 ? 1.35f : .24f;
        }
    }

    private void moveHostileShots(float seconds) {
        for (int i = hostileShots.size() - 1; i >= 0; i--) {
            Shot shot = hostileShots.get(i);
            shot.y += 258 * seconds;
            if (shot.y > HEIGHT + 10) {
                hostileShots.remove(i);
            } else if (shield == 0 && near(shot.x, shot.y, x, y, SHIP_RADIUS + 5)) {
                hostileShots.remove(i);
                damage();
            }
        }
    }

    private void damage() {
        if (lives == 0) return;
        lives--;
        impacts++;
        shield = 1.25f;
    }

    private static boolean near(float ax, float ay, float bx, float by, float radius) {
        float dx = ax - bx;
        float dy = ay - by;
        return dx * dx + dy * dy < radius * radius;
    }

    static float clamp(float value, float min, float max) {
        return Math.max(min, Math.min(max, value));
    }
}
