package br.dev.mattioli.mininave;

import android.content.SharedPreferences;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;

final class HighScores {
    record Entry(String name, int points) { }

    static final int MAX_NAME_LENGTH = 9;
    private static final List<Entry> DEFAULTS = Arrays.asList(
            new Entry("mattioli", 20000), new Entry("pam", 10000), new Entry("bruno", 5000),
            new Entry("zinn", 2500), new Entry("maya", 1250), new Entry("tulio", 625));

    private final SharedPreferences preferences;
    private final List<Entry> entries = new ArrayList<>(DEFAULTS.size());

    HighScores(SharedPreferences preferences) {
        this.preferences = preferences;
        for (int i = 0; i < DEFAULTS.size(); i++) {
            Entry original = DEFAULTS.get(i);
            entries.add(new Entry(preferences.getString("nome_" + i, original.name()),
                    preferences.getInt("pontos_" + i, original.points())));
        }
    }

    List<Entry> entries() {
        return Collections.unmodifiableList(entries);
    }

    void reset() {
        preferences.edit().clear().apply();
        entries.clear();
        entries.addAll(DEFAULTS);
    }

    boolean qualifies(int points) {
        return points > entries.get(entries.size() - 1).points();
    }

    void add(String name, int points) {
        if (!qualifies(points)) return;
        int position = 0;
        while (entries.get(position).points() >= points) position++;
        entries.add(position, new Entry(name, points));
        entries.remove(DEFAULTS.size());

        SharedPreferences.Editor changes = preferences.edit();
        for (int i = 0; i < entries.size(); i++) {
            Entry entry = entries.get(i);
            changes.putString("nome_" + i, entry.name()).putInt("pontos_" + i, entry.points());
        }
        changes.apply();
    }
}
