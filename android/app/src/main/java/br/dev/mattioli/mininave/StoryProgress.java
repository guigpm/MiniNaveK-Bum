package br.dev.mattioli.mininave;

import android.content.SharedPreferences;

final class StoryProgress {
    enum Chapter {
        DEPARTURE(-1, R.string.story_departure_title, R.string.story_departure),
        ASTEROIDS(0, R.string.story_asteroids_title, R.string.story_asteroids),
        CONTACT(1, R.string.story_contact_title, R.string.story_contact),
        EXILE(2, R.string.story_exile_title, R.string.story_exile),
        HYBRID(3, R.string.story_hybrid_title, R.string.story_hybrid),
        ALIEN(6, R.string.story_alien_title, R.string.story_alien);

        final int phase;
        final int title;
        final int text;

        Chapter(int phase, int title, int text) {
            this.phase = phase;
            this.title = title;
            this.text = text;
        }
    }

    private static final String LAST_COMPLETED = "ultima_fase_concluida";
    private final SharedPreferences preferences;

    StoryProgress(SharedPreferences preferences) {
        this.preferences = preferences;
    }

    boolean isUnlocked(Chapter chapter) {
        return chapter.phase <= preferences.getInt(LAST_COMPLETED, -1);
    }

    boolean campaignCompleted() {
        return preferences.getInt(LAST_COMPLETED, -1) >= Flight.LAST_PHASE;
    }

    boolean complete(int phase) {
        if (phase <= preferences.getInt(LAST_COMPLETED, -1)) return false;
        preferences.edit().putInt(LAST_COMPLETED, phase).apply();
        for (Chapter chapter : Chapter.values()) {
            if (chapter.phase == phase) return true;
        }
        return false;
    }

    void reset() {
        preferences.edit().remove(LAST_COMPLETED).apply();
    }
}
