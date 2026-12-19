package com.akbar.chessengine;

import android.app.Activity;
import android.os.Bundle;
import android.widget.TextView;
import android.view.Gravity;

public class MainActivity extends Activity {

    static {
        System.loadLibrary("ace");
    }

    public native String nativeGetEngineName();

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        TextView title = new TextView(this);
        title.setText(
            nativeGetEngineName() +
            "\n\nNative C++ Engine Connected!"
        );

        title.setTextSize(22);
        title.setGravity(Gravity.CENTER);

        setContentView(title);
    }
}
