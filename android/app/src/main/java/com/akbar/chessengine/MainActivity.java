package com.akbar.chessengine;

import android.app.Activity;
import android.os.Bundle;
import android.graphics.Color;
import android.graphics.Typeface;
import android.view.Gravity;
import android.view.View;
import android.widget.LinearLayout;
import android.widget.GridLayout;
import android.widget.TextView;

public class MainActivity extends Activity {

    static {
        System.loadLibrary("ace");
    }

    public native String nativeGetEngineName();
    public native String nativeFindBestMove(String fen, int depth);

    private final String[][] board = {
        {"♜","♞","♝","♛","♚","♝","♞","♜"},
        {"♟","♟","♟","♟","♟","♟","♟","♟"},
        {"","","","","","","",""},
        {"","","","","","","",""},
        {"","","","","","","",""},
        {"","","","","","","",""},
        {"♙","♙","♙","♙","♙","♙","♙","♙"},
        {"♖","♘","♗","♕","♔","♗","♘","♖"}
    };

    private TextView status;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        getWindow().setStatusBarColor(Color.rgb(18, 22, 30));
        getWindow().setNavigationBarColor(Color.rgb(18, 22, 30));

        LinearLayout root = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL);
        root.setGravity(Gravity.CENTER_HORIZONTAL);
        root.setPadding(12, 24, 12, 16);
        root.setBackgroundColor(Color.rgb(18, 22, 30));

        TextView title = new TextView(this);
        title.setText("CHESS ENGINE");
        title.setTextColor(Color.WHITE);
        title.setTextSize(25);
        title.setTypeface(null, Typeface.BOLD);
        title.setGravity(Gravity.CENTER);
        root.addView(title);

        TextView subtitle = new TextView(this);
        subtitle.setText("C++ Chess Engine");
        subtitle.setTextColor(Color.rgb(160, 170, 185));
        subtitle.setTextSize(14);
        subtitle.setGravity(Gravity.CENTER);
        root.addView(subtitle);

        TextView space = new TextView(this);
        space.setHeight(24);
        root.addView(space);

        GridLayout chessboard = new GridLayout(this);
        chessboard.setColumnCount(8);
        chessboard.setRowCount(8);

        int screenWidth = getResources()
                .getDisplayMetrics().widthPixels;
        float density = getResources()
                .getDisplayMetrics().density;

        int boardSize = (int)(screenWidth / density) - 24;
        int squareSize = (int)(boardSize * density / 8);

        for (int row = 0; row < 8; row++) {
            for (int col = 0; col < 8; col++) {

                TextView square = new TextView(this);

                square.setText(board[row][col]);
                square.setGravity(Gravity.CENTER);
                square.setTextSize(34);
                square.setTypeface(Typeface.create(
                        "sans-serif",
                        Typeface.NORMAL
                ));

                boolean light = (row + col) % 2 == 0;

                square.setBackgroundColor(
                    light
                    ? Color.rgb(238, 238, 210)
                    : Color.rgb(118, 150, 86)
                );

                if (!board[row][col].isEmpty()) {
                    boolean whitePiece = row >= 6;

                    square.setTextColor(
                        whitePiece
                        ? Color.WHITE
                        : Color.rgb(25, 25, 25)
                    );
                }

                GridLayout.LayoutParams params =
                        new GridLayout.LayoutParams();

                params.width = squareSize;
                params.height = squareSize;

                chessboard.addView(square, params);
            }
        }

        root.addView(chessboard);

        TextView gap = new TextView(this);
        gap.setHeight(22);
        root.addView(gap);

        status = new TextView(this);
        status.setText(
                "Native C++ Connected\n" +
                "Chessboard ready"
        );
        status.setTextColor(Color.rgb(100, 210, 140));
        status.setTextSize(15);
        status.setGravity(Gravity.CENTER);
        root.addView(status);

        setContentView(root);
    }
}
