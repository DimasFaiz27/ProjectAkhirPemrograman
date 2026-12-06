#include <ncurses.h>

using namespace std;

// Variabel permainan
int birdX = 12;
int birdY;
int score = 0;
int highScore = 0;       // Riwayat skor tertinggi
bool newHighScore = false; // Penanda rekor baru
int variasi = 0;

// Konfigurasi 3 pipa berderet 
const int JUMLAH_PIPA = 3;
int pipeX[JUMLAH_PIPA];
int pipeTop[JUMLAH_PIPA];
bool sudahLewat[JUMLAH_PIPA];

// Ukuran pipa
int gapSize = 7;    // Tinggi celah lubang
int pipeWidth = 5;  // Lebar pipa   
int jarakPipa = 28; // Jarak antar pipa 

// Fungsi menghitung tinggi lubang pipa
int hitungTinggiLubang(int urutan) {
    int minTop = 3;
    int maxTop = LINES - gapSize - 4;
    if (maxTop <= minTop) return minTop;

    int rentang = maxTop - minTop + 1;
    return minTop + ((urutan * 5 + 3) % rentang);
}

// Fungsi memulai permainan
void initGame() {
    birdY = LINES / 2;
    score = 0;
    newHighScore = false; // [2] Reset status rekor baru tiap mulai ulang
    variasi = 1;

    // Susun 3 pipa berderet dari kanan layar dengan jarak teratur
    for (int i = 0; i < JUMLAH_PIPA; i++) {
        pipeX[i] = COLS - 10 + (i * jarakPipa);
        pipeTop[i] = hitungTinggiLubang(variasi + i);
        sudahLewat[i] = false;
    }
}

// Fungsi menggambar satu pasang pipa atas & bawah dengan ujung bibir pipa
void gambarSatuPipa(int px, int pTop) {
    int pBottom = pTop + gapSize;

    for (int y = 1; y < LINES - 1; y++) {
        // Bagian pipa atas
        if (y < pTop) {
            for (int dx = 0; dx < pipeWidth; dx++) {
                int x = px + dx;
                if (x > 0 && x < COLS - 1) {
                    if (y == pTop - 1) {
                        // Bibir ujung pipa atas
                        const char* bibir = "[===]";
                        mvaddch(y, x, bibir[dx]);
                    } else {
                        // Badan pipa atas
                        const char* badan = " | | ";
                        mvaddch(y, x, badan[dx]);
                    }
                }
            }
        }
        // Bagian pipa bawah
        else if (y >= pBottom) {
            for (int dx = 0; dx < pipeWidth; dx++) {
                int x = px + dx;
                if (x > 0 && x < COLS - 1) {
                    if (y == pBottom) {
                        // Bibir ujung pipa bawah
                        const char* bibir = "[===]";
                        mvaddch(y, x, bibir[dx]);
                    } else {
                        // Badan pipa bawah
                        const char* badan = " | | ";
                        mvaddch(y, x, badan[dx]);
                    }
                }
            }
        }
    }
}

// Fungsi menggambar seluruh permainan
void drawGame() {
    erase();
    box(stdscr, 0, 0);

    // Menggambar semua pipa
    if (has_colors()) attron(COLOR_PAIR(2));
    for (int i = 0; i < JUMLAH_PIPA; i++) {
        gambarSatuPipa(pipeX[i], pipeTop[i]);
    }
    if (has_colors()) attroff(COLOR_PAIR(2));

    // Menampilkan burung
    if (has_colors()) attron(COLOR_PAIR(1));
    mvprintw(birdY, birdX, "(o>");
    if (has_colors()) attroff(COLOR_PAIR(1));

    // Menampilkan skor dan high score 
    mvprintw(1, 3, " Score: %d | High Score: %d ", score, highScore);

    refresh();
}

// Fungsi menggerakkan burung dan pipa
void updateGame() {
    // Gravitasi burung
    birdY++;

    // Cari posisi pipa paling kanan
    int pipaPalingKanan = pipeX[0];
    for (int i = 1; i < JUMLAH_PIPA; i++) {
        if (pipeX[i] > pipaPalingKanan) {
            pipaPalingKanan = pipeX[i];
        }
    }

    // Gerakkan semua pipa ke kiri
    for (int i = 0; i < JUMLAH_PIPA; i++) {
        pipeX[i]--;

        // Tambah skor tepat saat burung melewati pipa
        if (!sudahLewat[i] && pipeX[i] + pipeWidth < birdX) {
            score++;
            sudahLewat[i] = true;

            // Perbarui high score jika skor melampaui rekor
            if (score > highScore) {
                highScore = score;
                newHighScore = true;
            }
        }

        if (pipeX[i] + pipeWidth < 1) {
            pipeX[i] = pipaPalingKanan + jarakPipa;
            variasi++;
            pipeTop[i] = hitungTinggiLubang(variasi);
            sudahLewat[i] = false;
        }
    }
}

// Fungsi mengecek tabrakan
bool collision() {
    // Tabrakan dengan batas atas dan bawah layar
    if (birdY <= 0 || birdY >= LINES - 1) {
        return true;
    }

    // Tabrakan dengan salah satu pipa 
    int birdKanan = birdX + 2;
    for (int i = 0; i < JUMLAH_PIPA; i++) {
        int pipaKiri = pipeX[i] + 1;              
        int pipaKanan = pipeX[i] + pipeWidth - 2;

        if (birdKanan >= pipaKiri && birdX <= pipaKanan) {
            if (birdY < pipeTop[i] || birdY >= pipeTop[i] + gapSize) {
                return true;
            }
        }
    }

    return false;
}

// Fungsi menampilkan game over
void gameOver() {
    nodelay(stdscr, FALSE);
    erase();

    mvprintw(LINES / 2 - 3, COLS / 2 - 5, "GAME OVER");
    if (newHighScore && score > 0) {
        mvprintw(LINES / 2 - 2, COLS / 2 - 8, "NEW HIGH SCORE!");
    }
    mvprintw(LINES / 2, COLS / 2 - 8, "Score     : %d", score);
    mvprintw(LINES / 2 + 1, COLS / 2 - 8, "High Score: %d", highScore); // [4]
    mvprintw(LINES / 2 + 3, COLS / 2 - 9, "R = Restart");
    mvprintw(LINES / 2 + 4, COLS / 2 - 9, "Q = Quit");

    refresh();
}

// Program utama
int main() {
    initscr();
    noecho();
    cbreak();
    curs_set(0);
    keypad(stdscr, TRUE);

    if (has_colors()) {
        start_color();
        init_pair(1, COLOR_YELLOW, COLOR_BLACK); // Warna burung
        init_pair(2, COLOR_GREEN, COLOR_BLACK);  // Warna pipa
    }

    bool running = true;

    while (running) {
        erase();
        box(stdscr, 0, 0);

        mvprintw(LINES / 2 - 3, COLS / 2 - 6, "FLAPPY BIRD");
        mvprintw(LINES / 2 - 1, COLS / 2 - 8, "High Score: %d", highScore); // [4]
        mvprintw(LINES / 2 + 1, COLS / 2 - 12, "SPACE / W / UP = Start");
        mvprintw(LINES / 2 + 3, COLS / 2 - 12, "Q = Quit");

        refresh();

        nodelay(stdscr, FALSE);
        int key = getch();

        if (key == 'q' || key == 'Q') {
            break;
        }

        if (key != ' ' && key != 'w' && key != 'W' && key != KEY_UP) {
            continue;
        }

        initGame();
        nodelay(stdscr, TRUE);

        bool playing = true;

        while (playing) {
            key = getch();

            if (key == ' ' || key == 'w' || key == 'W' || key == KEY_UP) {
                birdY -= 3;
            }

            updateGame();
            drawGame();

            if (collision()) {
                playing = false;
            }

            napms(110);
        }

        gameOver();

        nodelay(stdscr, FALSE);
        int pilihan;
        do {
            pilihan = getch();
        } while (pilihan != 'r' && pilihan != 'R' &&
                 pilihan != 'q' && pilihan != 'Q');

        if (pilihan == 'q' || pilihan == 'Q') {
            running = false;
        }
    }

    endwin();
    return 0;
}