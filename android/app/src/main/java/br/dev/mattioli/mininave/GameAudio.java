package br.dev.mattioli.mininave;

import android.content.Context;
import android.media.AudioAttributes;
import android.media.MediaPlayer;
import android.media.SoundPool;

final class GameAudio {
    private final Context context;
    private final SoundPool sounds;
    private final int shot;
    private final int impact;
    private final int jump;
    private MediaPlayer music;
    private int theme;
    private boolean active;
    private float musicVolume;
    private float effectsVolume;

    GameAudio(Context context) {
        this.context = context;
        AudioAttributes attributes = new AudioAttributes.Builder()
                .setUsage(AudioAttributes.USAGE_GAME)
                .setContentType(AudioAttributes.CONTENT_TYPE_SONIFICATION)
                .build();
        sounds = new SoundPool.Builder().setMaxStreams(4).setAudioAttributes(attributes).build();
        shot = sounds.load(context, R.raw.som_disparo, 1);
        impact = sounds.load(context, R.raw.som_impacto, 1);
        jump = sounds.load(context, R.raw.som_salto, 1);
    }

    void volumes(int musicPercent, int effectsPercent) {
        musicVolume = musicPercent / 100f;
        effectsVolume = effectsPercent / 100f;
        if (music != null) music.setVolume(musicVolume, musicVolume);
    }

    void playTheme(boolean flying) {
        int track = flying ? R.raw.tema_voo : R.raw.tema_menu;
        if (track == theme) return;
        theme = track;
        if (music != null) music.release();
        music = MediaPlayer.create(context, track);
        if (music != null) {
            music.setLooping(true);
            music.setVolume(musicVolume, musicVolume);
            if (active) music.start();
        }
    }

    void resume() {
        active = true;
        if (music != null) music.start();
    }

    void pause() {
        active = false;
        if (music != null && music.isPlaying()) music.pause();
        sounds.autoPause();
    }

    void fire() { effect(shot, .22f); }
    void impact() { effect(impact, .55f); }
    void jump() { effect(jump, .7f); }

    private void effect(int id, float gain) {
        if (!active || effectsVolume == 0) return;
        float volume = effectsVolume * gain;
        sounds.play(id, volume, volume, 1, 0, 1);
    }

    void release() {
        if (music != null) music.release();
        sounds.release();
    }
}
