package br.dev.mattioli.mininave;

import android.hardware.Sensor;
import android.hardware.SensorEvent;
import android.hardware.SensorEventListener;
import android.hardware.SensorManager;
import android.view.Surface;

final class TiltInput implements SensorEventListener {
    private final SensorManager manager;
    private final float[] matrix = new float[9];
    private final float[] screen = new float[9];
    private int rotation;
    private boolean centered;
    private float centerX;
    private float centerY;
    float horizontal;
    float vertical;

    TiltInput(SensorManager manager) {
        this.manager = manager;
    }

    boolean start(int displayRotation) {
        rotation = displayRotation;
        recenter();
        return register(Sensor.TYPE_GAME_ROTATION_VECTOR)
                || register(Sensor.TYPE_GRAVITY)
                || register(Sensor.TYPE_ACCELEROMETER);
    }

    private boolean register(int type) {
        Sensor sensor = manager.getDefaultSensor(type);
        return sensor != null && manager.registerListener(this, sensor, SensorManager.SENSOR_DELAY_GAME);
    }

    void stop() {
        manager.unregisterListener(this);
        recenter();
    }

    void recenter() {
        centered = false;
        horizontal = vertical = 0;
    }

    @Override
    public void onSensorChanged(SensorEvent event) {
        float x;
        float y;
        if (event.sensor.getType() == Sensor.TYPE_GAME_ROTATION_VECTOR) {
            SensorManager.getRotationMatrixFromVector(matrix, event.values);
            switch (rotation) {
                case Surface.ROTATION_90 ->
                        SensorManager.remapCoordinateSystem(matrix, SensorManager.AXIS_Y, SensorManager.AXIS_MINUS_X, screen);
                case Surface.ROTATION_180 ->
                        SensorManager.remapCoordinateSystem(matrix, SensorManager.AXIS_MINUS_X, SensorManager.AXIS_MINUS_Y, screen);
                case Surface.ROTATION_270 ->
                        SensorManager.remapCoordinateSystem(matrix, SensorManager.AXIS_MINUS_Y, SensorManager.AXIS_X, screen);
                default -> System.arraycopy(matrix, 0, screen, 0, matrix.length);
            }
            // Última linha da matriz: projeção do eixo vertical nos eixos da tela.
            x = screen[6];
            y = screen[7];
        } else {
            float ax = event.values[0];
            float ay = event.values[1];
            switch (rotation) {
                case Surface.ROTATION_90 -> { x = ay; y = -ax; }
                case Surface.ROTATION_180 -> { x = -ax; y = -ay; }
                case Surface.ROTATION_270 -> { x = -ay; y = ax; }
                default -> { x = ax; y = ay; }
            }
            x /= SensorManager.GRAVITY_EARTH;
            y /= SensorManager.GRAVITY_EARTH;
        }
        if (!centered) {
            centerX = x;
            centerY = y;
            centered = true;
        }
        horizontal += 0.20f * (drive(centerX - x) - horizontal);
        vertical += 0.20f * (drive(y - centerY) - vertical);
    }

    private static float drive(float delta) {
        float magnitude = Flight.clamp((Math.abs(delta) - 0.045f) / 0.28f, 0, 1);
        return Math.copySign(magnitude, delta);
    }

    @Override
    public void onAccuracyChanged(Sensor sensor, int accuracy) {
    }
}
