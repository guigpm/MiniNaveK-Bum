package br.dev.mattioli.mininave;

enum ControlMode {
    SENSORS(R.string.control_sensors, R.string.tilt),
    JOYSTICK(R.string.control_joystick, R.string.joystick_hint),
    TOUCH(R.string.control_touch, R.string.touch_hint);

    final int label;
    final int hint;

    ControlMode(int label, int hint) {
        this.label = label;
        this.hint = hint;
    }

    static ControlMode fromPreference(String name) {
        for (ControlMode mode : values()) {
            if (mode.name().equals(name)) return mode;
        }
        return JOYSTICK;
    }
}
