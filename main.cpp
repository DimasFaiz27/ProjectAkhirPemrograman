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