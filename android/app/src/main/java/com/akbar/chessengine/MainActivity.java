
package com.akbar.chessengine;

import android.app.Activity;
import android.app.AlertDialog;
import android.content.Intent;
import android.net.Uri;
import android.os.Bundle;
import android.graphics.Color;
import android.graphics.Typeface;
import android.view.Gravity;
import android.widget.LinearLayout;
import android.widget.GridLayout;
import android.widget.TextView;
import android.widget.Button;
import android.widget.EditText;

import java.util.ArrayList;
import java.io.OutputStream;
import java.util.List;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;

public class MainActivity extends Activity {

    static {
        System.loadLibrary("ace");
    }

    public native String nativeGetEngineName();
    public native String nativeFindBestMove(String fen, int depth);
    public native String[] nativeGetLegalMoves(String fen);
    public native String nativeMakeMove(String fen, String uci);
    public native String nativeMoveToSAN(String fen, String uci);

    private static final int CREATE_PGN_FILE = 1001;
private static final int OPEN_PGN_FILE = 1002;

    private void exportPGN() {
        if (moveHistory.isEmpty()) {
            status.setText("Belum ada langkah untuk diekspor.");
            return;
        }

        Intent intent = new Intent(Intent.ACTION_CREATE_DOCUMENT);
        intent.addCategory(Intent.CATEGORY_OPENABLE);
        intent.setType("application/x-chess-pgn");
        intent.putExtra(Intent.EXTRA_TITLE, "chess_game.pgn");
        startActivityForResult(intent, CREATE_PGN_FILE);
    }

private void importPGN() {
    Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT);
    intent.addCategory(Intent.CATEGORY_OPENABLE);
    intent.setType("*/*");
    startActivityForResult(intent, OPEN_PGN_FILE);
}

    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);

        if (requestCode == CREATE_PGN_FILE && resultCode == RESULT_OK && data != null) {
            Uri uri = data.getData();

            try (OutputStream output = getContentResolver().openOutputStream(uri)) {
                if (output == null) throw new java.io.IOException("Gagal membuka file.");

                StringBuilder pgn = new StringBuilder();
                pgn.append("[Event \"Chess Engine Game\"]\n");
                pgn.append("[Site \"Android\"]\n");
                pgn.append("[Date \"????.??.??\"]\n");
                pgn.append("[Round \"-\"]\n");
                pgn.append("[White \"Player\"]\n");
                pgn.append("[Black \"Chess Engine\"]\n");
                pgn.append("[Result \"*\"]\n\n");

                for (int i = 0; i < moveHistory.size(); i += 2) {
                    pgn.append(i / 2 + 1).append(". ");
                    pgn.append(moveHistory.get(i)).append(" ");
                    if (i + 1 < moveHistory.size()) {
                        pgn.append(moveHistory.get(i + 1)).append(" ");
                    }
                }

                pgn.append("*\n");
                output.write(pgn.toString().getBytes(java.nio.charset.StandardCharsets.UTF_8));
                status.setText("PGN berhasil diekspor!");
            } catch (Exception e) {
                status.setText("Gagal ekspor PGN: " + e.getMessage());
            }

        } else if (requestCode == OPEN_PGN_FILE && resultCode == RESULT_OK && data != null) {
            Uri uri = data.getData();

            try (java.io.InputStream input = getContentResolver().openInputStream(uri)) {
                if (input == null) {
                    throw new java.io.IOException("File tidak bisa dibuka.");
                }

                java.io.BufferedReader reader = new java.io.BufferedReader(
                    new java.io.InputStreamReader(input, java.nio.charset.StandardCharsets.UTF_8));

                StringBuilder pgnText = new StringBuilder();
                String line;

                while ((line = reader.readLine()) != null) {
                    pgnText.append(line).append("\n");
                }

importPGNText(pgnText.toString());

            } catch (Exception e) {
                status.setText("Gagal membaca PGN: " + e.getMessage());
            }
        }
    }

    private static final String START_FEN =
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

    private String fen = START_FEN;

    private String difficulty = "Medium";

    private int getEngineDepth() {
        switch (difficulty) {
            case "Easy": return 3;
            case "Medium": return 8;
            case "Hard": return 15;
            case "Maximum": return 25;
            case "Extreme": return 35;
            default: return 8;
        }
    }

    private final ArrayList<String> history = new ArrayList<>();
    private final ExecutorService engineExecutor =
        Executors.newSingleThreadExecutor();

    private final TextView[][] squares = new TextView[8][8];

    private TextView status;
private TextView moveHistoryView;
private final ArrayList<String> moveHistory = new ArrayList<>();

private boolean historyStartWhite = true;
private int historyStartMoveNumber = 1;

    private int selected = -1;
    private String[] legalMoves = new String[0];

    private boolean thinking = false;
    private long generation = 0;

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
        subtitle.setText("Human vs C++ Engine");
        subtitle.setTextColor(Color.rgb(160, 170, 185));
        subtitle.setTextSize(14);
        subtitle.setGravity(Gravity.CENTER);
        root.addView(subtitle);

        TextView space = new TextView(this);
        space.setHeight(20);
        root.addView(space);

        GridLayout chessboard = new GridLayout(this);
        chessboard.setColumnCount(8);
        chessboard.setRowCount(8);

        float density = getResources().getDisplayMetrics().density;
        int screenWidth = getResources().getDisplayMetrics().widthPixels;
        int boardSize = (int)(screenWidth / density) - 24;
        int squareSize = (int)(boardSize * density / 8);

        for (int row = 0; row < 8; row++) {
            for (int col = 0; col < 8; col++) {

                TextView square = new TextView(this);
                square.setGravity(Gravity.CENTER);
                square.setTextSize(30);
                square.setPadding(0, 0, 0, 0);

                GridLayout.LayoutParams params =
                    new GridLayout.LayoutParams();

                params.width = squareSize;
                params.height = squareSize;

                final int r = row;
                final int c = col;

                square.setOnClickListener(v -> onSquareTap(r, c));

                squares[row][col] = square;
                chessboard.addView(square, params);
            }
        }

        root.addView(chessboard);

        TextView gap = new TextView(this);
        gap.setHeight(20);
        root.addView(gap);

        status = new TextView(this);
        status.setTextColor(Color.rgb(100, 210, 140));
        status.setTextSize(15);
        status.setGravity(Gravity.CENTER);
        root.addView(status);

LinearLayout controls = new LinearLayout(this);
controls.setGravity(Gravity.CENTER);
controls.setOrientation(LinearLayout.VERTICAL);

LinearLayout row1 = new LinearLayout(this);
row1.setGravity(Gravity.CENTER);
row1.setOrientation(LinearLayout.HORIZONTAL);

LinearLayout row2 = new LinearLayout(this);
row2.setGravity(Gravity.CENTER);
row2.setOrientation(LinearLayout.HORIZONTAL);

Button newGame = new Button(this);
newGame.setText("New Game");
newGame.setOnClickListener(v -> newGame());

Button undo = new Button(this);
undo.setText("Undo");
undo.setOnClickListener(v -> undoMove());

Button export = new Button(this);
export.setText("Export PGN");
export.setOnClickListener(v -> exportPGN());

Button importButton = new Button(this);
importButton.setText("Import PGN");
importButton.setOnClickListener(v -> importPGN());

Button loadFen = new Button(this);
loadFen.setText("Load FEN");
loadFen.setOnClickListener(v -> loadFenDialog());

row1.addView(newGame);
row1.addView(undo);
row1.addView(export);

row2.addView(importButton);
row2.addView(loadFen);

Button difficultyButton = new Button(this);
difficultyButton.setText("Difficulty: " + difficulty);
difficultyButton.setOnClickListener(v -> {
    String[] levels = {
        "Easy", "Medium", "Hard", "Maximum", "Extreme"
    };

    new android.app.AlertDialog.Builder(this)
        .setTitle("Select Difficulty")
        .setItems(levels, (dialog, which) -> {
            difficulty = levels[which];
            difficultyButton.setText("Difficulty: " + difficulty);
            status.setText("Difficulty set to " + difficulty
                + " - Depth " + getEngineDepth());
        })
        .show();
});

controls.addView(row1);
controls.addView(row2);
controls.addView(difficultyButton);

root.addView(controls);
moveHistoryView = new TextView(this);
moveHistoryView.setTextColor(Color.WHITE);
moveHistoryView.setTextSize(14);
moveHistoryView.setPadding(12, 16, 12, 16);
moveHistoryView.setBackgroundColor(Color.rgb(30, 36, 46));
moveHistoryView.setText("Move History\nBelum ada langkah");
root.addView(moveHistoryView);

        setContentView(root);

        renderBoard();
        status.setText("Your turn - White");
    }

    private char[][] readBoard() {
        char[][] board = new char[8][8];

        String placement = fen.split(" ")[0];
        String[] ranks = placement.split("/");

        for (int row = 0; row < 8; row++) {
            int col = 0;

            for (int i = 0; i < ranks[row].length(); i++) {
                char ch = ranks[row].charAt(i);

                if (Character.isDigit(ch)) {
                    int count = ch - '0';

                    for (int j = 0; j < count; j++) {
                        board[row][col++] = ' ';
                    }
                } else {
                    board[row][col++] = ch;
                }
            }
        }

        return board;
    }

    private String glyph(char piece) {
        switch (piece) {
            case 'K': return "♔";
            case 'Q': return "♕";
            case 'R': return "♖";
            case 'B': return "♗";
            case 'N': return "♘";
            case 'P': return "♙";

            case 'k': return "♚";
            case 'q': return "♛";
            case 'r': return "♜";
            case 'b': return "♝";
            case 'n': return "♞";
            case 'p': return "♟";

            default: return "";
        }
    }

    private void renderBoard() {
        char[][] board = readBoard();

        for (int row = 0; row < 8; row++) {
            for (int col = 0; col < 8; col++) {

                TextView square = squares[row][col];
                char piece = board[row][col];

                square.setText(glyph(piece));

                boolean light = (row + col) % 2 == 0;

                int color = light
                    ? Color.rgb(238, 238, 210)
                    : Color.rgb(118, 150, 86);

                int index = (7 - row) * 8 + col;

                if (selected == index) {
                    color = Color.rgb(246, 246, 105);
                } else if (isLegalDestination(row, col)) {
                    color = Color.rgb(180, 210, 100);
                }

                square.setBackgroundColor(color);

                square.setTextColor(
                    Character.isUpperCase(piece)
                        ? Color.WHITE
                        : Color.rgb(25, 25, 25)
                );
            }
        }
    }

    private boolean isLegalDestination(int row, int col) {
        if (selected == -1) return false;

        String from = squareName(
            selected / 8,
            selected % 8
        );

        String to = squareName(row, col);

        for (String move : legalMoves) {
            if (move.startsWith(from + to)) {
                return true;
            }
        }

        return false;
    }

    private String squareName(int rankIndex, int col) {
        return "" + (char)('a' + col) + (char)('1' + rankIndex);
    }

    private void onSquareTap(int row, int col) {
        if (thinking) return;

        int index = (7 - row) * 8 + col;
        char[][] board = readBoard();
        char piece = board[row][col];

        if (selected == -1) {

            if (piece == ' ' || !Character.isUpperCase(piece)) {
                return;
            }

            legalMoves = nativeGetLegalMoves(fen);

            if (legalMoves == null) return;

            String from = squareName(7 - row, col);

            boolean found = false;

            for (String move : legalMoves) {
                if (move.startsWith(from)) {
                    found = true;
                    break;
                }
            }

            if (found) {
                selected = index;
                renderBoard();
            }

            return;
        }

        if (selected == index) {
            selected = -1;
            renderBoard();
            return;
        }

        String from = squareName(
            selected / 8,
            selected % 8
        );

        String to = squareName(7 - row, col);

        List<String> choices = new ArrayList<>();

        for (String move : legalMoves) {
            if (move.startsWith(from + to)) {
                choices.add(move);
            }
        }

        if (!choices.isEmpty()) {
            if (choices.size() == 1) {
                makeHumanMove(choices.get(0));
            } else {
                showPromotionDialog(choices);
            }
            return;
        }

        if (piece != ' ' && Character.isUpperCase(piece)) {
            selected = index;
            legalMoves = nativeGetLegalMoves(fen);
        } else {
            selected = -1;
        }

        renderBoard();
    }

    private void showPromotionDialog(List<String> choices) {
        String[] names = new String[choices.size()];

        for (int i = 0; i < choices.size(); i++) {
            names[i] = choices.get(i).substring(4);
        }

        new AlertDialog.Builder(this)
            .setTitle("Promote Pawn")
            .setItems(names, (dialog, which) ->
                makeHumanMove(choices.get(which))
            )
            .show();
    }

private String cleanPGN(String pgn) {
    String text = pgn;

    text = text.replaceAll("(?s)\\{.*?\\}", " ");
    text = text.replaceAll("(?m);[^\\r\\n]*", " ");

    while (text.matches("(?s).*\\([^()]*\\).*")) {
        text = text.replaceAll("\\([^()]*\\)", " ");
    }

    text = text.replaceAll("(?m)^\\s*\\[.*?\\]\\s*$", " ");
    text = text.replaceAll("\\$\\d+", " ");
    text = text.replaceAll("\\d+\\.{1,3}", " ");
    text = text.replaceAll(
        "(?<!\\S)(1-0|0-1|1/2-1/2|\\*)(?!\\S)", " "
    );

    return text.replaceAll("\\s+", " ").trim();
}

private void importPGNText(String pgn) {
    try {
        String cleaned = cleanPGN(pgn);
if (cleaned.isEmpty()) {
    throw new Exception("File PGN kosong atau tidak memiliki langkah.");
}
        String[] tokens = cleaned.split("\\s+");

        String position = START_FEN;

        ArrayList<String> newHistory = new ArrayList<>();
        ArrayList<String> newMoves = new ArrayList<>();

        for (String token : tokens) {
            if (token.isEmpty()) continue;

            token = token.replaceAll("[!?]+$", "");
            token = token.replace("0-0-0", "O-O-O");
            token = token.replace("0-0", "O-O");

            String[] legal = nativeGetLegalMoves(position);

            if (legal == null) {
                throw new Exception("Gagal membaca langkah legal.");
            }

            String matchedMove = null;
            String matchedSAN = null;

            for (String move : legal) {
                String san = nativeMoveToSAN(position, move);

                if (san == null || san.startsWith("ERROR:")) {
                    continue;
                }

                if (san.equals(token)) {
                    matchedMove = move;
                    matchedSAN = san;
                    break;
                }

                String a = san.replaceAll("[+#]+$", "");
                String b = token.replaceAll("[+#]+$", "");

                if (a.equals(b)) {
                    matchedMove = move;
                    matchedSAN = san;
                    break;
                }
            }

            if (matchedMove == null) {
                throw new Exception("Langkah tidak dikenal: " + token);
            }

            newHistory.add(position);
            newMoves.add(matchedSAN);

            String next = nativeMakeMove(position, matchedMove);

            if (next == null || next.startsWith("ERROR:")) {
                throw new Exception("Gagal menjalankan: " + token);
            }

            position = next;
        }

        generation++;
        thinking = false;
        fen = position;
        historyStartWhite = true;
        historyStartMoveNumber = 1;

        history.clear();
        history.addAll(newHistory);

        moveHistory.clear();
        moveHistory.addAll(newMoves);

        selected = -1;
        legalMoves = new String[0];

        updateMoveHistory();
        renderBoard();

        status.setText("PGN berhasil diimpor!");

    } catch (Exception e) {
        status.setText("Import PGN gagal: " + e.getMessage());
    }
}

private void updateMoveHistory() {
    StringBuilder text = new StringBuilder("MOVE HISTORY\n\n");

    for (int i = 0; i < moveHistory.size(); i++) {
        boolean whiteMove = historyStartWhite
                ? (i % 2 == 0)
                : (i % 2 == 1);

        int moveNumber = historyStartMoveNumber
                + (historyStartWhite ? i / 2 : (i + 1) / 2);

        if (whiteMove) {
            text.append(moveNumber).append(". ");
        } else {
            text.append(moveNumber).append("... ");
        }

        text.append(moveHistory.get(i)).append("    ");

        if (!whiteMove) {
            text.append("\n");
        }
    }

    if (moveHistory.isEmpty()) {
        text.append("Belum ada langkah");
    }

    moveHistoryView.setText(text.toString());
}

private void makeHumanMove(String move) {
        history.add(fen);

        String san = nativeMoveToSAN(fen, move);
        String next = nativeMakeMove(fen, move);

        if (next == null || next.startsWith("ERROR:")) {
            history.remove(history.size() - 1);
            status.setText("Move error");
            return;
        }

        fen = next;
        moveHistory.add(san == null || san.startsWith("ERROR:") ? move : san);
updateMoveHistory();

       selected = -1;
        legalMoves = new String[0];

        renderBoard();
        startEngineMove();
    }

    private void startEngineMove() {
        thinking = true;
        status.setText("Engine is thinking...");

        long token = generation;
        String position = fen;

        engineExecutor.execute(() -> {

            String move = nativeFindBestMove(position, getEngineDepth());
            String next = null;
            String san = null;

            if (move != null && !move.equals("0000")) {
                san = nativeMoveToSAN(position, move);
                next = nativeMakeMove(position, move);
            }

            String result = next;
            final String sanResult = san;

            runOnUiThread(() -> {

                if (token != generation || !fen.equals(position)) {
                    return;
                }

                thinking = false;

                if (move == null || move.equals("0000")) {
                    status.setText("Game over!");
                    return;
                }

                if (result == null || result.startsWith("ERROR:")) {
                    status.setText("Engine move error");
                    return;
                }

                history.add(fen);
              moveHistory.add(sanResult == null || sanResult.startsWith("ERROR:") ? move : sanResult);
updateMoveHistory();

                fen = result;

                renderBoard();
                status.setText("Your turn - White");
            });
        });
    }

private void loadFenDialog() {
    EditText input = new EditText(this);
    input.setSingleLine(false);
    input.setMinLines(2);
    input.setText(fen);
    input.setHint("Paste FEN di sini");

    new AlertDialog.Builder(this)
        .setTitle("Load FEN")
        .setView(input)
        .setNegativeButton("Batal", null)
        .setPositiveButton("Load", (dialog, which) -> {
            String newFen = input.getText().toString().trim();

            String[] moves = nativeGetLegalMoves(newFen);

            if (moves == null) {
                status.setText("FEN tidak valid!");
                return;
            }

            generation++;
            thinking = false;
            fen = newFen;

            String[] fenParts = newFen.trim().split("\\s+");
            historyStartWhite = fenParts[1].equals("w");
            historyStartMoveNumber = Integer.parseInt(fenParts[5]);

            history.clear();
            moveHistory.clear();
            updateMoveHistory();

            selected = -1;
            legalMoves = moves;

            renderBoard();
if (newFen.split(" ")[1].equals("b")) {
    startEngineMove();
} else {
    status.setText("FEN berhasil dimuat! Your turn - White");
}
})
        .show();
}

    private void newGame() {
        generation++;
        thinking = false;

        fen = START_FEN;
        historyStartWhite = true;
        historyStartMoveNumber = 1;
        history.clear();
moveHistory.clear();
updateMoveHistory();

        selected = -1;
        legalMoves = new String[0];

        renderBoard();
        status.setText("New game - Your turn");
    }

    private void undoMove() {
        if (thinking || history.isEmpty()) return;

        generation++;

        fen = history.remove(history.size() - 1);

        if (!moveHistory.isEmpty()) {
            moveHistory.remove(moveHistory.size() - 1);
        }

        updateMoveHistory();

        selected = -1;
        legalMoves = new String[0];

        renderBoard();
        status.setText("Move undone - Your turn");
    }

    @Override
    protected void onDestroy() {
        super.onDestroy();
        engineExecutor.shutdownNow();
    }
}
