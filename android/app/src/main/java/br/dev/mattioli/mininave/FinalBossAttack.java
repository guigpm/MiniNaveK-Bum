package br.dev.mattioli.mininave;

final class FinalBossAttack {
    static final float BEAM_RADIUS = 6;
    private static final float WARNING_SECONDS = 1.4f;
    private static final float FIRING_SECONDS = 1.6f;
    private static final float RECOVERY_SECONDS = 3.8f;
    private static final float[][] PATTERNS = {
            {-.52f, 0, .52f},
            {-.62f, -.40f, -.18f},
            {.18f, .40f, .62f}
    };

    record Cannon(float baseX, float baseY, float muzzleX, float muzzleY, float endX) {
        boolean intersects(float x, float y) {
            float dx = endX - muzzleX;
            float dy = Flight.HEIGHT - muzzleY;
            float offsetX = x - muzzleX;
            float offsetY = y - muzzleY;
            float along = Flight.clamp((offsetX * dx + offsetY * dy) / (dx * dx + dy * dy), 0, 1);
            float distanceX = offsetX - along * dx;
            float distanceY = offsetY - along * dy;
            float radius = Flight.SHIP_RADIUS + BEAM_RADIUS;
            return distanceX * distanceX + distanceY * distanceY <= radius * radius;
        }
    }

    final Cannon[] cannons = new Cannon[3];
    private Flight.Beam beam;
    private int pattern;
    private float remaining;
    private boolean hit;

    FinalBossAttack() {
        reset();
    }

    void reset() {
        beam = Flight.Beam.IDLE;
        remaining = .9f;
        pattern = 0;
        hit = false;
    }

    Flight.Beam beam() {
        return beam;
    }

    boolean shielded() {
        return beam != Flight.Beam.IDLE;
    }

    float extension() {
        return beam == Flight.Beam.FIRING ? 1 : Math.min(1, (WARNING_SECONDS - remaining) / .35f);
    }

    void step(float seconds, float bossX, float bossY) {
        remaining -= seconds;
        if (remaining > 0) return;
        switch (beam) {
            case IDLE -> {
                for (int i = 0; i < cannons.length; i++) {
                    float angle = PATTERNS[pattern][i];
                    float baseX = bossX + (i - 1) * 36;
                    float baseY = bossY + 31;
                    float muzzleX = baseX + 24 * (float) Math.sin(angle);
                    float muzzleY = baseY + 24 * (float) Math.cos(angle);
                    float endX = muzzleX + (Flight.HEIGHT - muzzleY) * (float) Math.tan(angle);
                    cannons[i] = new Cannon(baseX, baseY, muzzleX, muzzleY, endX);
                }
                pattern = (pattern + 1) % PATTERNS.length;
                beam = Flight.Beam.CHARGING;
                remaining += WARNING_SECONDS;
            }
            case CHARGING -> {
                beam = Flight.Beam.FIRING;
                remaining += FIRING_SECONDS;
                hit = false;
            }
            case FIRING -> {
                beam = Flight.Beam.IDLE;
                remaining += RECOVERY_SECONDS;
            }
        }
    }

    boolean hitsPlayer(float x, float y) {
        if (beam != Flight.Beam.FIRING || hit) return false;
        for (Cannon cannon : cannons) {
            if (cannon.intersects(x, y)) {
                hit = true;
                return true;
            }
        }
        return false;
    }
}
