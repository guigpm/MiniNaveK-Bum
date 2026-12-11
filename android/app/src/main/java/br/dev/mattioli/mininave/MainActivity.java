package br.dev.mattioli.mininave;

import android.app.Activity;
import android.content.SharedPreferences;
import android.content.res.ColorStateList;
import android.graphics.Typeface;
import android.graphics.drawable.GradientDrawable;
import android.graphics.drawable.RippleDrawable;
import android.hardware.SensorManager;
import android.os.Build;
import android.os.Bundle;
import android.view.Gravity;
import android.view.View;
import android.view.WindowInsets;
import android.widget.Button;
import android.widget.FrameLayout;
import android.widget.LinearLayout;
import android.widget.RadioButton;
import android.widget.RadioGroup;
import android.widget.ScrollView;
import android.widget.SeekBar;
import android.widget.TextView;

import java.util.function.IntConsumer;

public final class MainActivity extends Activity {
    private static final int LIGHT = 0xfff2f5fb;
    private static final int MUTED = 0xffa9b6cf;
    private static final int ACCENT = 0xffffac65;
    private static final int MATCH = -1;
    private static final int WRAP = -2;

    private enum Page { MENU, OPTIONS, GAME, RESULT }

    private TiltInput tilt;
    private GameAudio audio;
    private SharedPreferences preferences;
    private FrameLayout overlay;
    private FlightView game;
    private Page page;
    private ControlMode controls;
    private boolean hasSensor;
    private int music, effects, particles;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        preferences = getSharedPreferences("voo", MODE_PRIVATE);
        music = preferences.getInt("musica", 55);
        effects = preferences.getInt("efeitos", 65);
        particles = preferences.getInt("particulas", 70);
        controls = ControlMode.fromPreference(preferences.getString("controle", null));
        tilt = new TiltInput(getSystemService(SensorManager.class));
        audio = new GameAudio(this);
        audio.volumes(music, effects);
        setVolumeControlStream(android.media.AudioManager.STREAM_MUSIC);

        FrameLayout root = new FrameLayout(this);
        root.setBackgroundColor(0xff080d18);
        root.setOnApplyWindowInsetsListener((view, insets) -> {
            if (Build.VERSION.SDK_INT >= 30) {
                var safe = insets.getInsets(WindowInsets.Type.systemBars() | WindowInsets.Type.displayCutout());
                view.setPadding(safe.left, safe.top, safe.right, safe.bottom);
            } else {
                view.setPadding(insets.getSystemWindowInsetLeft(), insets.getSystemWindowInsetTop(),
                        insets.getSystemWindowInsetRight(), insets.getSystemWindowInsetBottom());
            }
            return insets;
        });
        game = new FlightView(this, tilt, audio, () -> show(Page.RESULT));
        game.setEffects(particles);
        root.addView(game, new FrameLayout.LayoutParams(MATCH, MATCH));
        overlay = new FrameLayout(this);
        root.addView(overlay, new FrameLayout.LayoutParams(MATCH, MATCH));
        setContentView(root);
        show(Page.MENU);
    }

    @Override
    protected void onResume() {
        super.onResume();
        audio.resume();
        game.resume();
        if (page == Page.GAME) {
            startControls();
            show(Page.GAME);
        }
    }

    @Override
    protected void onPause() {
        game.pause();
        audio.pause();
        tilt.stop();
        super.onPause();
    }

    @Override
    protected void onDestroy() {
        audio.release();
        super.onDestroy();
    }

    @Override
    public void onBackPressed() {
        if (page == Page.MENU) finish();
        else show(Page.MENU);
    }

    private void show(Page next) {
        if (page == Page.GAME && next != Page.GAME) tilt.stop();
        page = next;
        overlay.removeAllViews();
        switch (page) {
            case MENU -> {
                game.showMenu(false);
                showMainMenu();
            }
            case OPTIONS -> {
                game.showMenu(true);
                showOptions();
            }
            case GAME -> showFlightBar(false);
            case RESULT -> showFlightBar(true);
        }
    }

    private void play() {
        startControls();
        game.startGame();
        show(Page.GAME);
    }

    private void startControls() {
        hasSensor = controls == ControlMode.SENSORS
                && tilt.start(getWindowManager().getDefaultDisplay().getRotation());
        game.setControls(controls == ControlMode.SENSORS && !hasSensor ? ControlMode.JOYSTICK : controls);
    }

    private void showMainMenu() {
        TextView title = label("MINI NAVE\nK-BUM", 46, LIGHT);
        title.setGravity(Gravity.CENTER);
        title.setTypeface(Typeface.create("sans-serif-condensed", Typeface.BOLD));
        title.setLetterSpacing(.075f);
        FrameLayout.LayoutParams headline = new FrameLayout.LayoutParams(MATCH, WRAP, Gravity.TOP);
        headline.topMargin = dp(37);
        overlay.addView(title, headline);

        LinearLayout actions = column();
        addButton(actions, "Jogar", true, this::play);
        addButton(actions, "Configurar", false, () -> show(Page.OPTIONS));
        addButton(actions, "Sair", false, this::finish);
        FrameLayout.LayoutParams bottom = new FrameLayout.LayoutParams(MATCH, WRAP, Gravity.BOTTOM);
        bottom.setMargins(dp(36), 0, dp(36), dp(24));
        overlay.addView(actions, bottom);
    }

    private void showOptions() {
        ScrollView scroll = new ScrollView(this);
        scroll.setFillViewport(true);
        LinearLayout options = column();
        options.setGravity(Gravity.CENTER_VERTICAL);
        options.setPadding(dp(23), dp(22), dp(23), dp(20));
        options.setBackground(surface(0xf2111929, 0xff32435b, 22));
        TextView title = label("Configurações", 27, LIGHT);
        title.setTypeface(Typeface.DEFAULT_BOLD);
        options.addView(title);
        addControlChoices(options);
        addSlider(options, "Música", music, value -> {
            music = value;
            save("musica", value);
            audio.volumes(music, effects);
        }, false);
        addSlider(options, "Efeitos sonoros", effects, value -> {
            effects = value;
            save("efeitos", value);
            audio.volumes(music, effects);
        }, false);
        addSlider(options, "Efeitos gráficos", particles, value -> {
            particles = value;
            save("particulas", value);
            game.setEffects(value);
        }, true);
        addButton(options, "Voltar", true, () -> show(Page.MENU));

        scroll.addView(options, new ScrollView.LayoutParams(MATCH, WRAP));
        FrameLayout.LayoutParams position = new FrameLayout.LayoutParams(MATCH, WRAP, Gravity.CENTER);
        position.setMargins(dp(25), dp(12), dp(25), dp(12));
        overlay.addView(scroll, position);
    }

    private void addControlChoices(LinearLayout options) {
        LinearLayout.LayoutParams heading = new LinearLayout.LayoutParams(MATCH, WRAP);
        heading.topMargin = dp(18);
        options.addView(label(getString(R.string.control_title), 15, LIGHT), heading);
        RadioGroup choices = new RadioGroup(this);
        choices.setOrientation(LinearLayout.VERTICAL);
        TextView hint = label(getString(controls.hint), 12, MUTED);
        for (ControlMode mode : ControlMode.values()) {
            RadioButton choice = new RadioButton(this);
            choice.setId(View.generateViewId());
            choice.setText(mode.label);
            choice.setTextColor(LIGHT);
            choice.setButtonTintList(ColorStateList.valueOf(ACCENT));
            choice.setMinHeight(dp(48));
            choices.addView(choice, new RadioGroup.LayoutParams(MATCH, WRAP));
            if (mode == controls) choices.check(choice.getId());
            choice.setOnClickListener(view -> {
                controls = mode;
                preferences.edit().putString("controle", mode.name()).apply();
                hint.setText(mode.hint);
            });
        }
        options.addView(choices);
        options.addView(hint);
    }

    private void addSlider(LinearLayout panel, String name, int initial, IntConsumer change, boolean graphics) {
        TextView value = label("", 15, LIGHT);
        TextView hint = label("", 12, MUTED);
        updateSliderLabel(value, hint, name, initial, graphics);
        LinearLayout.LayoutParams heading = new LinearLayout.LayoutParams(MATCH, WRAP);
        heading.topMargin = dp(22);
        panel.addView(value, heading);

        SeekBar slider = new SeekBar(this);
        slider.setMax(100);
        slider.setProgress(initial);
        slider.setContentDescription(name);
        slider.setProgressTintList(ColorStateList.valueOf(ACCENT));
        slider.setThumbTintList(ColorStateList.valueOf(ACCENT));
        slider.setPadding(dp(8), 0, dp(8), 0);
        panel.addView(slider, new LinearLayout.LayoutParams(MATCH, dp(44)));
        if (graphics) panel.addView(hint);
        slider.setOnSeekBarChangeListener(new SeekBar.OnSeekBarChangeListener() {
            @Override
            public void onProgressChanged(SeekBar seekBar, int progress, boolean fromUser) {
                updateSliderLabel(value, hint, name, progress, graphics);
                if (fromUser) change.accept(progress);
            }

            @Override public void onStartTrackingTouch(SeekBar seekBar) { }
            @Override public void onStopTrackingTouch(SeekBar seekBar) {
                if (name.equals("Efeitos sonoros")) audio.impact();
            }
        });
    }

    private void updateSliderLabel(TextView value, TextView hint, String name, int percent, boolean graphics) {
        value.setText(getString(R.string.setting_level, name, percent));
        if (graphics) {
            hint.setText(percent == 0 ? getString(R.string.fixed_effects)
                    : getString(R.string.particle_limit, percent));
        }
    }

    private void showFlightBar(boolean result) {
        LinearLayout bar = new LinearLayout(this);
        bar.setGravity(Gravity.CENTER_VERTICAL);
        bar.setPadding(dp(11), 0, dp(11), 0);
        bar.setBackgroundColor(0xe6080d18);
        if (!result) {
            int hintText = controls == ControlMode.SENSORS && !hasSensor ? R.string.no_sensor : controls.hint;
            TextView hint = label(getString(hintText), 12, MUTED);
            bar.addView(hint, new LinearLayout.LayoutParams(0, WRAP, 1));
            if (hasSensor) {
                bar.addView(button(getString(R.string.recenter), false, tilt::recenter),
                        new LinearLayout.LayoutParams(WRAP, dp(40)));
            }
        } else {
            bar.addView(button(getString(R.string.play_again), true, this::play),
                    new LinearLayout.LayoutParams(0, dp(43), 1));
        }
        LinearLayout.LayoutParams menuPosition = new LinearLayout.LayoutParams(WRAP, dp(40));
        menuPosition.leftMargin = dp(7);
        bar.addView(button("Menu", false, () -> show(Page.MENU)), menuPosition);
        overlay.addView(bar, new FrameLayout.LayoutParams(MATCH, dp(53), Gravity.BOTTOM));
    }

    private void save(String key, int value) {
        preferences.edit().putInt(key, value).apply();
    }

    private LinearLayout column() {
        LinearLayout layout = new LinearLayout(this);
        layout.setOrientation(LinearLayout.VERTICAL);
        return layout;
    }

    private TextView label(String text, int size, int color) {
        TextView view = new TextView(this);
        view.setText(text);
        view.setTextSize(size);
        view.setTextColor(color);
        return view;
    }

    private void addButton(LinearLayout panel, String title, boolean primary, Runnable action) {
        LinearLayout.LayoutParams position = new LinearLayout.LayoutParams(MATCH, dp(50));
        position.topMargin = dp(9);
        panel.addView(button(title, primary, action), position);
    }

    private Button button(String title, boolean primary, Runnable action) {
        Button button = new Button(this);
        button.setAllCaps(false);
        button.setTypeface(Typeface.DEFAULT_BOLD);
        button.setText(title);
        button.setTextSize(15);
        button.setTextColor(primary ? 0xff281407 : LIGHT);
        button.setMinimumHeight(0);
        button.setMinHeight(0);
        button.setPadding(dp(11), 0, dp(11), 0);
        button.setBackground(new RippleDrawable(ColorStateList.valueOf(0x32ffffff),
                surface(primary ? ACCENT : 0xec1b293f, primary ? ACCENT : 0xff40516c, 10), null));
        button.setOnClickListener(view -> action.run());
        return button;
    }

    private GradientDrawable surface(int color, int stroke, int radius) {
        GradientDrawable shape = new GradientDrawable();
        shape.setColor(color);
        shape.setCornerRadius(dp(radius));
        shape.setStroke(dp(1), stroke);
        return shape;
    }

    private int dp(int value) {
        return Math.round(value * getResources().getDisplayMetrics().density);
    }
}
