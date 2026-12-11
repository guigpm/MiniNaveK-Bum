package br.dev.mattioli.mininave;

import java.util.ArrayList;
import java.util.Comparator;
import java.util.List;

final class Flight {
    static final float WIDTH = 360;
    static final float HEIGHT = 640;
    static final float SHIP_RADIUS = 16;
    static final float SHIP_MESH_RADIUS = 24;
    static final int LAST_PHASE = 8;
    private static final float SHOT_INTERVAL = 0.18f;
    private static final float SHIP_SPEED = 270;
    private static final float BOSS_INTRO_SECONDS = 5.5f;
    private static final float BOSS_ENTRY_Y = 115;
    static final float BOSS_BEAM_RADIUS = 24;
    static final float LASER_RADIUS = 11;
    private static final float[] LASER_RECHARGES = {60, 30, 15, 15, 15};

    enum Result { ACTIVE, LOST, NEXT_PHASE, CLEARED }
    enum Beam { IDLE, CHARGING, FIRING }

    enum Ship {
        HUMAN(3, 1, 28, 1.75f),
        HYBRID(3, 2, 13, 2.7f),
        ALIEN(5, 4, 13, 1.3f);

        final int lives, gunCount;
        final float shotLength, shotRadius;

        Ship(int lives, int gunCount, float shotLength, float shotRadius) {
            this.lives = lives;
            this.gunCount = gunCount;
            this.shotLength = shotLength;
            this.shotRadius = shotRadius;
        }
    }

    record Mount(float x, float y, float z) {
        float screenX(Flight flight) {
            float angle = flight.shipBank();
            return flight.x + (x * (float) Math.cos(angle) + z * (float) Math.sin(angle)) * SHIP_MESH_RADIUS;
        }

        float screenY(Flight flight) {
            float angle = flight.shipBank();
            float depth = z * (float) Math.cos(angle) - x * (float) Math.sin(angle);
            return flight.y + (y * .94f - depth * .34f) * SHIP_MESH_RADIUS;
        }
    }

    enum Kind {
        FLUX("Flux", "flux", 132, 13, 1, 100),
        MARCO("Marco", "marco", 105, 15, 2, 150),
        METEOR("meteoros", "meteoro", 145, 15, 3, 50),
        CRYWOLVES("Crywolves", "crywolves", 112, 15, 4, 200),
        TIFIZ("Tifiz", "tifiz", 107, 16, 3, 250),
        DRAKE("Drake", "drake", 125, 14, 4, 300),
        BIZOROX("BizoroX", "bizorox", 108, 17, 5, 350),
        PURPLE_REAVENS("PurpleReavens", "purple-reavens", 112, 15, 4, 400),
        CHAOS_KNIGHT("ChaosKnight", "chaos-knight", 120, 16, 6, 450),
        AXE("Axe", "axe", 106, 18, 8, 500),
        BOSS(null, null, 79, 38, 36, 1500),
        PURSUER(null, null, 140, 39, 0, 0),
        FLAGSHIP(null, null, 105, 57, 0, 0);

        final String map, mesh;
        final float speed;
        final float radius;
        final int strength;
        final int points;

        Kind(String map, String mesh, float speed, float radius, int strength, int points) {
            this.map = map;
            this.mesh = mesh;
            this.speed = speed;
            this.radius = radius;
            this.strength = strength;
            this.points = points;
        }

        boolean isBoss() { return map == null; }
    }

    record Spawn(float time, float x, int sprite, Kind kind) {}

    static final class Enemy {
        final Spawn spawn;
        float x;
        float y = -24;
        float velocityX;
        final int maxStrength;
        int strength;

        Enemy(Spawn spawn, int strength) {
            this.spawn = spawn;
            x = spawn.x();
            this.strength = maxStrength = strength;
        }
    }

    static final class Shot {
        final float vx, vy;
        float x, y;

        Shot(float x, float y, float vx, float vy) {
            this.x = x;
            this.y = y;
            this.vx = vx;
            this.vy = vy;
        }
    }

    private static final int[] BOSS_STRENGTH = {36, 54, 74, 94, 112, 150, 198};
    private static final int[] BOSS_POINTS = {1500, 1750, 2200, 2800, 3450, 4000, 10000};

    final List<Enemy> enemies = new ArrayList<>();
    final List<Shot> shots = new ArrayList<>();
    final List<Shot> hostileShots = new ArrayList<>();
    private final List<List<Spawn>> stages;
    private final List<List<Mount>> guns;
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
    Beam bossBeam = Beam.IDLE;
    float bossBeamX, bossBeamY;
    private float bossBeamTimer;
    private boolean bossBeamHit;
    final FinalBossAttack finalBossAttack = new FinalBossAttack();
    int laserUses;
    float laserCharge, laserBurst;
    private float laserTick;
    private boolean invincible;

    Flight(List<List<Spawn>> spawns, List<List<Mount>> guns) {
        stages = new ArrayList<>(spawns);
        this.guns = guns;
        for (List<Spawn> stage : stages) stage.sort(Comparator.comparingDouble(Spawn::time));
        reset(0, false);
    }

    void reset(int initialPhase, boolean invincible) {
        if (initialPhase < 0 || initialPhase >= stages.size()) {
            throw new IllegalArgumentException("Fase inicial inválida: " + initialPhase);
        }
        phase = initialPhase;
        this.invincible = invincible;
        lives = ship().lives;
        points = 0;
        shotsFired = impacts = 0;
        startPhase();
    }

    void advance() {
        if (result != Result.NEXT_PHASE) return;
        Ship previous = ship();
        phase++;
        if (ship() != previous) lives = ship().lives;
        startPhase();
    }

    Ship ship() {
        if (phase >= 7) return Ship.ALIEN;
        return phase >= 4 ? Ship.HYBRID : Ship.HUMAN;
    }

    float shipBank() {
        return bank * .6f;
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
        bossBeam = Beam.IDLE;
        bossBeamTimer = 2.1f;
        bossBeamHit = false;
        finalBossAttack.reset();
        laserUses = ship() == Ship.ALIEN ? LASER_RECHARGES.length : 0;
        laserCharge = laserUses > 0 ? LASER_RECHARGES[0] : 0;
        laserBurst = laserTick = 0;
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
            for (Mount gun : guns.get(ship().ordinal())) {
                shots.add(new Shot(gun.screenX(this), gun.screenY(this), 0, -525));
            }
            shotsFired++;
            shotTime += SHOT_INTERVAL;
        }
        while (nextWave < waves.size() && elapsed >= waves.get(nextWave).time()) {
            Spawn spawn = waves.get(nextWave++);
            enemies.add(new Enemy(spawn, spawn.kind().strength));
        }
        moveEnemies(seconds);
        moveShots(seconds);
        updateLaser(seconds);
        moveHostileShots(seconds);
        if (lives == 0) result = Result.LOST;
        else if (nextWave == waves.size() && enemies.isEmpty()) {
            if (phase < 2 || bossArrived) {
                result = phase == stages.size() - 1 ? Result.CLEARED : Result.NEXT_PHASE;
            } else {
                startBoss();
            }
        }
    }

    boolean bossSpeaking() {
        return bossIntroRemaining > 0;
    }

    boolean fireLaser() {
        if (result != Result.ACTIVE || laserUses == 0 || laserCharge > 0) return false;
        laserUses--;
        laserCharge = laserUses == 0 ? 0 : LASER_RECHARGES[LASER_RECHARGES.length - laserUses];
        laserBurst = 1.05f;
        laserTick = 0;
        return true;
    }

    float laserProgress() {
        return laserUses == 0 ? 0 : 1 - laserCharge / LASER_RECHARGES[LASER_RECHARGES.length - laserUses];
    }

    private void updateLaser(float seconds) {
        laserCharge = Math.max(0, laserCharge - seconds);
        if (laserBurst <= 0) return;
        laserBurst = Math.max(0, laserBurst - seconds);
        laserTick -= seconds;
        if (laserTick > 0) return;
        laserTick += .12f;
        for (int i = enemies.size() - 1; i >= 0; i--) {
            Enemy enemy = enemies.get(i);
            if (enemy.y <= y && Math.abs(enemy.x - x) <= LASER_RADIUS + enemy.spawn.kind().radius) {
                hitEnemy(i, 6);
            }
        }
    }

    private void startBoss() {
        shots.clear();
        hostileShots.clear();
        Kind kind = phase == 2 ? Kind.BOSS : phase < 7 ? Kind.PURSUER : Kind.FLAGSHIP;
        Enemy boss = new Enemy(new Spawn(elapsed, WIDTH / 2, 0, kind), BOSS_STRENGTH[phase - 2]);
        boss.velocityX = kind.speed;
        enemies.add(boss);
        bossArrived = true;
        bossIntroRemaining = phase == 2 ? BOSS_INTRO_SECONDS : 0;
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
                case CRYWOLVES, TIFIZ, DRAKE, BIZOROX, PURPLE_REAVENS, CHAOS_KNIGHT, AXE -> moveFormation(enemy);
                case BOSS -> moveBoss(enemy, seconds);
                case PURSUER -> {
                    if (phase == 3) moveWhiteBoss(enemy, seconds);
                    else movePursuer(enemy, seconds);
                }
                case FLAGSHIP -> moveFlagship(enemy, seconds);
            }
            enemy.x = clamp(enemy.x, kind.radius, WIDTH - kind.radius);
            if (enemy.y > HEIGHT + 24) {
                enemies.remove(i);
            } else if (shield == 0 && near(x, y, enemy.x, enemy.y, SHIP_RADIUS + kind.radius)) {
                damage();
                if (!kind.isBoss()) enemies.remove(i);
            }
        }
    }

    private void moveFormation(Enemy enemy) {
        float age = elapsed - enemy.spawn.time();
        float anchor = enemy.spawn.x();
        enemy.y = -24 + enemy.spawn.kind().speed * age;
        switch (enemy.spawn.kind()) {
            case CRYWOLVES -> enemy.y += 18 * (float) Math.sin(age * 3.2f);
            case TIFIZ -> {
                enemy.x = anchor + 17 * (float) Math.sin(age * 3.2f);
                enemy.y += 14 * (float) Math.sin(age * 4);
            }
            case DRAKE -> {
                float lane = anchor < WIDTH / 2 ? WIDTH * .29f : WIDTH * .71f;
                enemy.x = anchor + (lane - anchor) * Math.min(age / 3, .7f);
            }
            case PURPLE_REAVENS -> {
                enemy.x = anchor + 24 * (float) Math.sin(elapsed * 3.1f);
                enemy.y += 20 * (float) Math.cos(elapsed * 3.1f);
            }
            case CHAOS_KNIGHT -> {
                float offset = 21 * (float) Math.sin(elapsed * 5.2f);
                enemy.x = anchor + offset;
                enemy.y += offset;
            }
            case AXE -> {
                enemy.x = anchor + 34 * (float) Math.sin(elapsed * 3.7f);
                enemy.y += 20 * (float) Math.cos(elapsed * 3.7f);
            }
            default -> { }
        }
    }

    private void moveShots(float seconds) {
        Ship player = ship();
        for (int i = shots.size() - 1; i >= 0; i--) {
            Shot shot = shots.get(i);
            float previousY = shot.y;
            shot.y += shot.vy * seconds;
            if (shot.y < -10) {
                shots.remove(i);
                continue;
            }
            for (int j = enemies.size() - 1; j >= 0; j--) {
                Enemy enemy = enemies.get(j);
                float hitY = clamp(enemy.y, shot.y - player.shotLength, previousY);
                float radius = enemy.spawn.kind().radius + player.shotRadius;
                if (!near(shot.x, hitY, enemy.x, enemy.y, radius)) continue;
                hitEnemy(j, 1);
                shots.remove(i);
                break;
            }
        }
    }

    private void hitEnemy(int index, int amount) {
        Enemy enemy = enemies.get(index);
        if (isFinalBoss(enemy) && finalBossAttack.shielded()) return;
        enemy.strength -= amount;
        if (enemy.strength > 0) return;
        Kind kind = enemy.spawn.kind();
        points += kind.isBoss() ? BOSS_POINTS[phase - 2] : kind.points;
        if (kind.isBoss()) bossBeam = Beam.IDLE;
        if (isFinalBoss(enemy)) finalBossAttack.reset();
        enemies.remove(index);
        impacts++;
    }

    boolean isFinalBoss(Enemy enemy) {
        return phase == LAST_PHASE && enemy.spawn.kind() == Kind.FLAGSHIP;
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
            hostileShots.add(new Shot(boss.x + side * 26, boss.y + 28, 0, 258));
            bossBurst = (bossBurst + 1) % 6;
            bossShotTime = bossBurst == 0 ? 1.35f : .24f;
        }
    }

    private void movePursuer(Enemy boss, float seconds) {
        if (enterBoss(boss, seconds)) return;
        float age = elapsed - boss.spawn.time();
        float speed = boss.spawn.kind().speed + (phase - 3) * 7;
        boolean charging = age % 6.4f < 3.6f;
        float targetY = charging ? clamp(y + 15, BOSS_ENTRY_Y, HEIGHT - boss.spawn.kind().radius) : BOSS_ENTRY_Y;
        boss.x += clamp((x - boss.x) * 2, -speed, speed) * seconds;
        boss.y += clamp(targetY - boss.y, -speed * 1.6f * seconds, speed * seconds);
    }

    private void moveWhiteBoss(Enemy boss, float seconds) {
        if (enterBoss(boss, seconds)) return;
        bossBeamTimer -= seconds;
        switch (bossBeam) {
            case IDLE -> {
                boss.x += clamp((x - boss.x) * 2, -98, 98) * seconds;
                if (bossBeamTimer <= 0) {
                    bossBeam = Beam.CHARGING;
                    bossBeamX = clamp(boss.x, Kind.PURSUER.radius, WIDTH - Kind.PURSUER.radius);
                    bossBeamY = boss.y + 24;
                    bossBeamTimer = 1.35f;
                }
            }
            case CHARGING -> {
                if (bossBeamTimer <= 0) {
                    bossBeam = Beam.FIRING;
                    bossBeamTimer = 1.05f;
                    bossBeamHit = false;
                }
            }
            case FIRING -> {
                if (!bossBeamHit && shield == 0 && y >= bossBeamY
                        && Math.abs(x - bossBeamX) <= BOSS_BEAM_RADIUS + SHIP_RADIUS) {
                    damage();
                    bossBeamHit = true;
                }
                if (bossBeamTimer <= 0) {
                    bossBeam = Beam.IDLE;
                    bossBeamTimer = 3.2f;
                }
            }
        }
    }

    private void moveFlagship(Enemy boss, float seconds) {
        if (enterBoss(boss, seconds)) return;
        float age = elapsed - boss.spawn.time();
        boolean finalBoss = isFinalBoss(boss);
        float targetX = WIDTH / 2 + (finalBoss ? 76 : 106) * (float) Math.sin(age * .78f);
        if (finalBoss && boss.strength <= boss.maxStrength / 2) {
            if (!finalBossAttack.shielded()) {
                boss.x += clamp(targetX - boss.x, -78 * seconds, 78 * seconds);
            }
            finalBossAttack.step(seconds, boss.x, boss.y);
            if (shield == 0 && finalBossAttack.hitsPlayer(x, y)) damage();
            return;
        }
        boss.x = targetX;
        bossShotTime -= seconds;
        if (bossShotTime > 0) return;

        int rays = finalBoss ? 9 : 5;
        int gap = finalBoss ? (bossBurst % 2 == 0 ? 2 : 6) : -2;
        float aim = finalBoss ? .34f * (float) Math.sin(bossBurst * 1.35f)
                : clamp((float) Math.atan2(x - boss.x, Math.max(80, y - boss.y)), -.48f, .48f);
        float spread = finalBoss ? .21f : .23f;
        float speed = finalBoss ? 157 : 151;
        for (int ray = 0; ray < rays; ray++) {
            if (ray == gap || ray == gap + 1) continue;
            float angle = aim + (ray - (rays - 1) * .5f) * spread;
            hostileShots.add(new Shot(boss.x, boss.y + 38, speed * (float) Math.sin(angle),
                    speed * (float) Math.cos(angle)));
        }
        bossBurst++;
        bossShotTime = !finalBoss ? .85f : bossBurst % 5 == 0 ? 1f : .56f;
    }

    private boolean enterBoss(Enemy boss, float seconds) {
        if (boss.y >= BOSS_ENTRY_Y) return false;
        boss.y = Math.min(BOSS_ENTRY_Y, boss.y + boss.spawn.kind().speed * seconds);
        return true;
    }

    private void moveHostileShots(float seconds) {
        for (int i = hostileShots.size() - 1; i >= 0; i--) {
            Shot shot = hostileShots.get(i);
            shot.x += shot.vx * seconds;
            shot.y += shot.vy * seconds;
            if (shot.y > HEIGHT + 10 || shot.x < -10 || shot.x > WIDTH + 10) {
                hostileShots.remove(i);
            } else if (shield == 0 && near(shot.x, shot.y, x, y, SHIP_RADIUS + 5)) {
                hostileShots.remove(i);
                damage();
            }
        }
    }

    private void damage() {
        if (invincible || lives == 0) return;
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
