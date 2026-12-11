package br.dev.mattioli.mininave;

import android.app.Activity;
import android.app.AlertDialog;
import android.content.SharedPreferences;
import android.content.res.ColorStateList;
import android.graphics.Canvas;
import android.graphics.Typeface;
import android.graphics.drawable.GradientDrawable;
import android.graphics.drawable.RippleDrawable;
import android.graphics.drawable.StateListDrawable;
import android.hardware.SensorManager;
import android.os.Build;
import android.os.Bundle;
import android.text.InputFilter;
import android.text.InputType;
import android.util.TypedValue;
import android.view.Gravity;
import android.view.View;
import android.view.WindowInsets;
import android.view.inputmethod.EditorInfo;
import android.view.inputmethod.InputMethodManager;
import android.widget.ArrayAdapter;
import android.widget.Button;
import android.widget.EditText;
import android.widget.FrameLayout;
import android.widget.ImageButton;
import android.widget.LinearLayout;
import android.widget.RadioButton;
import android.widget.RadioGroup;
import android.widget.ScrollView;
import android.widget.SeekBar;
import android.widget.Spinner;
import android.widget.Switch;
import android.widget.TextView;
import android.widget.Toast;

import java.util.function.IntConsumer;

public final class MainActivity extends Activity {
    private static final int LIGHT = 0xfff2f5fb;
    private static final int MUTED = 0xffa9b6cf;
    private static final int ACCENT = 0xffffac65;
    private static final int MATCH = -1;
    private static final int WRAP = -2;
    private static final boolean FREE_PLAY_DURING_DEVELOPMENT = true;

    private enum Page { MENU, OPTIONS, FREE_PLAY, GAME, PAUSED, PAUSE_OPTIONS, RESULT, RECORDS, STORY }

    private TiltInput tilt;
    private GameAudio audio;
    private LegacyMenuFont menuFont, titleFont;
    private SharedPreferences preferences;
    private HighScores highScores;
    private StoryProgress storyProgress;
    private StoryProgress.Chapter readingChapter;
    private FrameLayout overlay;
    private FlightView game;
    private ImageButton pauseButton;
    private Page page;
    private ControlMode controls;
    private boolean freePlay;
    private int freePlayPhase;
    private boolean freePlayInvincible;
    private int music, effects, particles;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        menuFont = new LegacyMenuFont(getAssets(), 32);
        titleFont = new LegacyMenuFont(getAssets(), 64);
        preferences = getSharedPreferences("voo", MODE_PRIVATE);
        highScores = new HighScores(getSharedPreferences("recordes", MODE_PRIVATE));
        storyProgress = new StoryProgress(getSharedPreferences("historia", MODE_PRIVATE));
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
        game = new FlightView(this, tilt, audio, this::unlockStory, () -> {
            if (page == Page.GAME) show(Page.RESULT);
        });
        game.setEffects(particles);
        game.addOnLayoutChangeListener((view, left, top, right, bottom, oldLeft, oldTop, oldRight, oldBottom) -> {
            if (pauseButton != null) game.positionPauseButton(pauseButton, dp(48));
        });
        root.addView(game, new FrameLayout.LayoutParams(MATCH, MATCH));
        overlay = new FrameLayout(this);
        root.addView(overlay, new FrameLayout.LayoutParams(MATCH, MATCH));
        setContentView(root);
        show(Page.MENU);
    }

    @Override
    protected void onResume() {
        super.onResume();
        if (page == Page.PAUSED || page == Page.PAUSE_OPTIONS) return;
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
        switch (page) {
            case MENU -> finish();
            case GAME -> pauseFlight();
            case PAUSED -> continueFlight();
            case PAUSE_OPTIONS -> show(Page.PAUSED);
            case OPTIONS, FREE_PLAY, RESULT, RECORDS -> show(Page.MENU);
            case STORY -> leaveStory();
        }
    }

    private void show(Page next) {
        if (page == Page.GAME && next != Page.GAME) tilt.stop();
        page = next;
        overlay.removeAllViews();
        game.setLaserButton(null);
        pauseButton = null;
        boolean modal = next == Page.PAUSED || next == Page.PAUSE_OPTIONS || next == Page.RESULT;
        overlay.setBackgroundColor(modal ? 0xc4080d18 : 0x00000000);
        overlay.setClickable(modal);
        switch (page) {
            case MENU -> {
                readingChapter = null;
                game.showMenu(false);
                showMainMenu();
            }
            case OPTIONS -> {
                game.showMenu(true);
                showOptions(Page.MENU);
            }
            case FREE_PLAY -> {
                game.showMenu(true);
                showFreePlay();
            }
            case GAME -> {
                showPauseButton();
                showLaserButton();
            }
            case PAUSED -> showPauseMenu();
            case PAUSE_OPTIONS -> showOptions(Page.PAUSED);
            case RESULT -> showResultMenu();
            case RECORDS -> {
                game.showMenu(true);
                showRecords();
            }
            case STORY -> {
                game.showMenu(true);
                showStory();
            }
        }
    }

    private void startRun(boolean freePlay) {
        this.freePlay = freePlay;
        game.startGame(freePlay ? freePlayPhase : 0, freePlay && freePlayInvincible);
        continueFlight();
    }

    private void pauseFlight() {
        if (game.hasResult()) {
            show(Page.RESULT);
            return;
        }
        game.pause();
        audio.pause();
        show(Page.PAUSED);
    }

    private void continueFlight() {
        startControls();
        game.resume();
        audio.resume();
        show(Page.GAME);
    }

    private void exitFlight() {
        show(Page.MENU);
        game.resume();
        audio.resume();
    }

    private void startControls() {
        ControlMode mode = controls;
        if (mode == ControlMode.SENSORS && !tilt.start(getWindowManager().getDefaultDisplay().getRotation())) {
            Toast.makeText(this, R.string.no_sensor, Toast.LENGTH_SHORT).show();
            mode = ControlMode.JOYSTICK;
        }
        game.setControls(mode);
    }

    private void showMainMenu() {
        ScrollView scroll = new ScrollView(this);
        scroll.setFillViewport(true);
        LinearLayout menu = column();
        menu.setPadding(dp(36), dp(37), dp(36), dp(24));
        TextView title = label("", 49, LIGHT);
        title.setText(titleFont.style("MINI NAVE\nK-BUM"));
        title.setGravity(Gravity.CENTER);
        title.setAutoSizeTextTypeUniformWithConfiguration(22, 49, 1, TypedValue.COMPLEX_UNIT_SP);
        title.setMaxLines(2);
        menu.addView(title, new LinearLayout.LayoutParams(MATCH, WRAP));
        menu.addView(game.menuPreview(), new LinearLayout.LayoutParams(MATCH, dp(136), 1));

        addButton(menu, "Jogar", true, () -> startRun(false));
        if (FREE_PLAY_DURING_DEVELOPMENT || storyProgress.campaignCompleted()) {
            addButton(menu, getString(R.string.free_play), false, () -> show(Page.FREE_PLAY));
        }
        addButton(menu, getString(R.string.high_scores), false, () -> show(Page.RECORDS));
        addButton(menu, getString(R.string.story_title), false, () -> show(Page.STORY));
        addButton(menu, getString(R.string.configure), false, () -> show(Page.OPTIONS));
        addButton(menu, "Sair", false, this::finish);
        scroll.addView(menu, new ScrollView.LayoutParams(MATCH, WRAP));
        overlay.addView(scroll, new FrameLayout.LayoutParams(MATCH, MATCH));
    }

    private void showFreePlay() {
        LinearLayout panel = showGamePanel(getString(R.string.free_play));
        panel.addView(label(getString(R.string.free_play_hint), 14, MUTED));

        TextView phaseLabel = label(getString(R.string.free_play_initial_phase), 15, LIGHT);
        LinearLayout.LayoutParams heading = new LinearLayout.LayoutParams(MATCH, WRAP);
        heading.topMargin = dp(18);
        panel.addView(phaseLabel, heading);

        String[] phases = new String[Flight.LAST_PHASE + 1];
        phases[0] = getString(R.string.free_play_prologue);
        for (int phase = 1; phase <= Flight.LAST_PHASE; phase++) {
            phases[phase] = getString(R.string.free_play_phase, phase);
        }
        Spinner phaseSelector = new Spinner(this);
        phaseSelector.setId(View.generateViewId());
        phaseLabel.setLabelFor(phaseSelector.getId());
        ArrayAdapter<String> adapter = new ArrayAdapter<>(this, android.R.layout.simple_spinner_item, phases);
        adapter.setDropDownViewResource(android.R.layout.simple_spinner_dropdown_item);
        phaseSelector.setAdapter(adapter);
        phaseSelector.setSelection(freePlayPhase);
        panel.addView(phaseSelector, new LinearLayout.LayoutParams(MATCH, dp(48)));

        Switch invincible = new Switch(this);
        invincible.setText(R.string.free_play_invincible);
        invincible.setTextColor(LIGHT);
        invincible.setChecked(freePlayInvincible);
        panel.addView(invincible, new LinearLayout.LayoutParams(MATCH, dp(50)));
        addButton(panel, getString(R.string.free_play_start), true, () -> {
            freePlayPhase = phaseSelector.getSelectedItemPosition();
            freePlayInvincible = invincible.isChecked();
            startRun(true);
        });
        addButton(panel, getString(R.string.go_back), false, () -> show(Page.MENU));
    }

    private void showOptions(Page returnPage) {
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
        addButton(options, getString(R.string.reset_progress), false, this::confirmResetProgress);
        addButton(options, "Voltar", true, () -> show(returnPage));

        scroll.addView(options, new ScrollView.LayoutParams(MATCH, WRAP));
        FrameLayout.LayoutParams position = new FrameLayout.LayoutParams(MATCH, WRAP, Gravity.CENTER);
        position.setMargins(dp(25), dp(12), dp(25), dp(12));
        overlay.addView(scroll, position);
    }

    private void confirmResetProgress() {
        new AlertDialog.Builder(this)
                .setTitle(R.string.reset_progress)
                .setMessage(R.string.reset_progress_message)
                .setNegativeButton(android.R.string.cancel, null)
                .setPositiveButton(R.string.reset_progress_action, (dialog, which) -> {
                    storyProgress.reset();
                    highScores.reset();
                    Toast.makeText(this, R.string.reset_progress_done, Toast.LENGTH_SHORT).show();
                }).show();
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

    private void showPauseButton() {
        pauseButton = new ImageButton(this);
        pauseButton.setImageResource(R.drawable.ic_pause_settings);
        pauseButton.setContentDescription(getString(R.string.pause_game));
        pauseButton.setTooltipText(getString(R.string.pause_game));
        pauseButton.setBackground(new RippleDrawable(ColorStateList.valueOf(0x40ffffff), null,
                surface(0xffffffff, 0xffffffff, 24)));
        pauseButton.setOnClickListener(view -> pauseFlight());
        int size = dp(48);
        overlay.addView(pauseButton, new FrameLayout.LayoutParams(size, size, Gravity.TOP | Gravity.START));
        game.positionPauseButton(pauseButton, size);
    }

    private void showLaserButton() {
        LaserButton button = new LaserButton(this);
        FrameLayout.LayoutParams position = new FrameLayout.LayoutParams(dp(74), dp(74), Gravity.BOTTOM | Gravity.END);
        position.setMarginEnd(dp(18));
        position.bottomMargin = dp(18);
        overlay.addView(button, position);
        button.setOnClickListener(view -> game.fireSpecial());
        game.setLaserButton(button);
    }

    private void showPauseMenu() {
        LinearLayout panel = showGamePanel(getString(R.string.pause_title));
        if (controls == ControlMode.SENSORS) {
            panel.addView(label(getString(R.string.resume_calibration), 13, MUTED));
        }
        addButton(panel, getString(R.string.resume_game), true, this::continueFlight);
        addButton(panel, getString(R.string.configure), false, () -> show(Page.PAUSE_OPTIONS));
        addButton(panel, getString(R.string.leave_match), false, this::exitFlight);
    }

    private void showResultMenu() {
        LinearLayout panel = showGamePanel(getString(game.resultTitle(freePlay)));
        int score = game.score();
        panel.addView(label(getResources().getQuantityString(R.plurals.score_total, score, score), 18, ACCENT));
        if (!freePlay && highScores.qualifies(score)) addRecordEntry(panel, score);
        addButton(panel, getString(R.string.play_again), true, () -> startRun(freePlay));
        addButton(panel, "Menu", false, () -> show(Page.MENU));
    }

    private void addRecordEntry(LinearLayout panel, int score) {
        TextView heading = label(getString(R.string.new_high_score), 17, LIGHT);
        LinearLayout.LayoutParams spacing = new LinearLayout.LayoutParams(MATCH, WRAP);
        spacing.topMargin = dp(16);
        panel.addView(heading, spacing);

        EditText name = new EditText(this);
        name.setHint(R.string.record_name);
        name.setSingleLine(true);
        name.setInputType(InputType.TYPE_CLASS_TEXT | InputType.TYPE_TEXT_FLAG_CAP_SENTENCES);
        name.setImeOptions(EditorInfo.IME_ACTION_DONE);
        name.setFilters(new InputFilter[]{new InputFilter.LengthFilter(HighScores.MAX_NAME_LENGTH)});
        panel.addView(name, new LinearLayout.LayoutParams(MATCH, WRAP));

        Runnable saveRecord = () -> {
            String player = name.getText().toString().trim();
            if (player.isEmpty()) {
                name.setError(getString(R.string.record_name_required));
                return;
            }
            highScores.add(player, score);
            getSystemService(InputMethodManager.class).hideSoftInputFromWindow(name.getWindowToken(), 0);
            show(Page.RECORDS);
        };
        name.setOnEditorActionListener((view, action, event) -> {
            if (action != EditorInfo.IME_ACTION_DONE) return false;
            saveRecord.run();
            return true;
        });
        addButton(panel, getString(R.string.save_high_score), false, saveRecord);
    }

    private void showRecords() {
        LinearLayout panel = showGamePanel(getString(R.string.high_scores));
        int position = 1;
        for (HighScores.Entry entry : highScores.entries()) {
            LinearLayout row = new LinearLayout(this);
            row.setGravity(Gravity.CENTER_VERTICAL);
            row.addView(label(Integer.toString(position++), 15, MUTED),
                    new LinearLayout.LayoutParams(dp(31), WRAP));
            row.addView(label(entry.name(), 17, LIGHT), new LinearLayout.LayoutParams(0, WRAP, 1));
            TextView points = label(Integer.toString(entry.points()), 17, ACCENT);
            points.setGravity(Gravity.END);
            row.addView(points, new LinearLayout.LayoutParams(WRAP, WRAP));
            panel.addView(row, new LinearLayout.LayoutParams(MATCH, dp(43)));
        }
        addButton(panel, getString(R.string.go_back), true, () -> show(Page.MENU));
    }

    private void showStory() {
        if (readingChapter == null) {
            LinearLayout panel = showGamePanel(getString(R.string.story_title));
            for (StoryProgress.Chapter chapter : StoryProgress.Chapter.values()) {
                if (!storyProgress.isUnlocked(chapter)) continue;
                addButton(panel, getString(chapter.title), false, () -> {
                    readingChapter = chapter;
                    show(Page.STORY);
                });
            }
            addButton(panel, getString(R.string.go_back), true, this::leaveStory);
        } else {
            LinearLayout panel = showGamePanel(getString(readingChapter.title));
            TextView story = label(getString(readingChapter.text), 16, LIGHT);
            story.setLineSpacing(dp(4), 1);
            LinearLayout.LayoutParams spacing = new LinearLayout.LayoutParams(MATCH, WRAP);
            spacing.topMargin = dp(14);
            spacing.bottomMargin = dp(8);
            panel.addView(story, spacing);
            addButton(panel, getString(R.string.go_back), true, this::leaveStory);
        }
    }

    private void leaveStory() {
        Page next = readingChapter == null ? Page.MENU : Page.STORY;
        readingChapter = null;
        show(next);
    }

    private void unlockStory(int phase) {
        if (!freePlay && storyProgress.complete(phase)) {
            Toast.makeText(this, R.string.story_unlocked, Toast.LENGTH_SHORT).show();
        }
    }

    private LinearLayout showGamePanel(String title) {
        LinearLayout panel = column();
        panel.setPadding(dp(23), dp(20), dp(23), dp(20));
        panel.setBackground(surface(0xf2111929, 0xff32435b, 22));
        TextView heading = label(title, 27, LIGHT);
        heading.setTypeface(Typeface.DEFAULT_BOLD);
        panel.addView(heading);
        FrameLayout.LayoutParams position = new FrameLayout.LayoutParams(MATCH, WRAP, Gravity.CENTER);
        position.setMargins(dp(28), 0, dp(28), 0);
        ScrollView scroll = new ScrollView(this);
        scroll.addView(panel, new ScrollView.LayoutParams(MATCH, WRAP));
        overlay.addView(scroll, position);
        return panel;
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
        boolean bitmapLabel = menuFont.supports(title);
        Button button = new Button(this) {
            @Override
            protected void onDraw(Canvas canvas) {
                super.onDraw(canvas);
                if (bitmapLabel) {
                    menuFont.drawCentered(canvas, title, getWidth() * .5f, getHeight() * .5f,
                            Math.min(getTextSize(), getHeight() * .8f), getWidth() - getPaddingLeft() - getPaddingRight());
                }
            }
        };
        button.setAllCaps(false);
        button.setText(title);
        button.setTextColor(bitmapLabel ? 0x00000000 : LIGHT);
        button.setMaxLines(1);
        button.setTextSize(23);
        button.setMinimumHeight(0);
        button.setMinHeight(0);
        button.setPadding(dp(11), 0, dp(11), 0);
        StateListDrawable background = new StateListDrawable();
        background.addState(new int[]{android.R.attr.state_pressed}, metalButton(primary, true));
        background.addState(new int[]{android.R.attr.state_focused}, metalButton(primary, true));
        background.addState(new int[]{}, metalButton(primary, false));
        button.setBackground(new RippleDrawable(ColorStateList.valueOf(0x22ffffff), background, null));
        button.setOnClickListener(view -> action.run());
        return button;
    }

    private GradientDrawable metalButton(boolean primary, boolean active) {
        int[] colors = active ? new int[]{0xff1b2029, 0xff56616f, 0xff10131a}
                : new int[]{0xff11151b, 0xff303945, 0xff080a0f};
        GradientDrawable shape = new GradientDrawable(GradientDrawable.Orientation.TOP_BOTTOM, colors);
        shape.setCornerRadius(dp(9));
        shape.setStroke(dp(1), primary ? ACCENT : active ? LIGHT : 0xff566373);
        return shape;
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
