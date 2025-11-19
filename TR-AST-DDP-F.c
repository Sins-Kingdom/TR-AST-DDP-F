/*
 program_full_final.c
 Versi final (full):
  - Boxed UI (centered)
  - Modern in-place loading bar (no duplication)
  - Batu-Gunting-Kertas game
  - Bendera tampil seperti gambar (ANSI color if supported; fallback ASCII)
  - Safe input using fgets
  - Windows best-effort VT enable and CP UTF-8
  - Single file

 Compile:
   gcc -std=c99 -Wall -O2 -o program program_full_final.c
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
  #include <windows.h>
#else
  #include <unistd.h>
#endif

/* -------- Configuration -------- */
const char *USERNAME = "admin";
const char *PASSWORD = "123";
const int BOX_WIDTH = 58;       /* width of boxed UI (>= 30 recommended) */
const int FLAG_BLOCK_WIDTH = 20;/* width of colored flag block area */
int SUPPORTS_ANSI = 0;          /* will be set at startup if terminal supports ANSI */

/* -------- Helpers -------- */
static void msleep(int ms) {
#ifdef _WIN32
    Sleep(ms);
#else
    usleep(ms * 1000);
#endif
}

/* Attempt to enable ANSI (VT) on Windows, and set UTF-8 output */
static void enable_terminal_features(void) {
#ifdef _WIN32
    /* Enable Virtual Terminal Processing (Windows 10+) */
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= 0x0004; /* ENABLE_VIRTUAL_TERMINAL_PROCESSING */
            if (SetConsoleMode(hOut, dwMode)) {
                SUPPORTS_ANSI = 1;
            }
        }
        /* Set UTF-8 output code page to help render block characters */
        SetConsoleOutputCP(CP_UTF8);
    }
#else
    /* On Unix-like, assume ANSI support in modern terminals */
    SUPPORTS_ANSI = 1;
#endif
}

/* Safe read line */
static void read_line(char *buf, size_t n) {
    if (!fgets(buf, (int)n, stdin)) { buf[0] = '\0'; return; }
    size_t L = strlen(buf);
    if (L > 0 && buf[L-1] == '\n') buf[L-1] = '\0';
}

/* Box drawing helpers */
static void print_top_border(void) {
    putchar('+');
    for (int i = 0; i < BOX_WIDTH - 2; ++i) putchar('-');
    puts("+");
}
static void print_bottom_border(void) { print_top_border(); }
static void print_empty_line(void) {
    putchar('|');
    for (int i = 0; i < BOX_WIDTH - 2; ++i) putchar(' ');
    puts("|");
}
static void print_centered_line(const char *s) {
    int inner = BOX_WIDTH - 2;
    int len = (int)strlen(s);
    if (len >= inner) {
        printf("|%.*s|\n", inner, s);
        return;
    }
    int left = (inner - len) / 2;
    putchar('|');
    for (int i = 0; i < left; ++i) putchar(' ');
    fputs(s, stdout);
    for (int i = 0; i < inner - left - len; ++i) putchar(' ');
    puts("|");
}

/* Show a prompt inside a box; user types on the input line inside the box */
static void boxed_prompt(const char *title, const char *prompt, char *out, size_t outlen) {
    int inner = BOX_WIDTH - 2;
    print_top_border();
    print_empty_line();
    print_centered_line(title);
    print_empty_line();
    print_centered_line(prompt);
    /* input line inside box */
    putchar('|');
    int left = (inner - 40) / 2;
    if (left < 1) left = 1;
    for (int i = 0; i < left; ++i) putchar(' ');
    printf("> ");
    fflush(stdout);
    read_line(out, outlen);
    int used = left + 2 + (int)strlen(out);
    int remain = inner - used;
    if (remain < 0) remain = 0;
    for (int i = 0; i < remain; ++i) putchar(' ');
    puts("|");
    print_bottom_border();
}

/* boxed integer prompt with validation */
static int boxed_prompt_int(const char *title, const char *prompt) {
    char buf[128];
    int v;
    while (1) {
        boxed_prompt(title, prompt, buf, sizeof(buf));
        if (sscanf(buf, "%d", &v) == 1) return v;
        print_top_border(); print_centered_line("Input tidak valid: masukkan angka!"); print_bottom_border();
    }
}

/* yes/no inside box */
static int boxed_prompt_yesno(const char *title, const char *prompt) {
    char buf[32];
    while (1) {
        boxed_prompt(title, prompt, buf, sizeof(buf));
        if (buf[0] == 'Y' || buf[0] == 'y') return 1;
        if (buf[0] == 'N' || buf[0] == 'n') return 0;
        print_top_border(); print_centered_line("Input tidak valid: ketik Y atau N"); print_bottom_border();
    }
}

/* -------- Modern in-place loading bar --------
   Uses carriage return \r to overwrite a single line.
   Also prints an optional boxed header above to keep UI neat.
*/
static void loading_bar_inplace(const char *label, int duration_ms) {
    /* Draw a small boxed header once, then the bar on next line */
    print_top_border();
    print_empty_line();
    print_centered_line(label);
    print_empty_line();
    print_bottom_border();

    const int total = 100; /* percent steps */
    int sleep_ms = duration_ms / total;
    if (sleep_ms < 5) sleep_ms = 5;
    const int bar_width = 36;
    for (int p = 0; p <= total; ++p) {
        int filled = (p * bar_width) / 100;
        printf("\r[");
        for (int i = 0; i < filled; ++i) putchar('=');
        for (int i = filled; i < bar_width; ++i) putchar(' ');
        printf("] %3d%%", p);
        fflush(stdout);
        msleep(sleep_ms);
    }
    putchar('\n');
}

/* -------- Flag drawing (ANSI color or fallback ASCII) -------- */
static void draw_flag_colored(int H) {
    /* ANSI colored version for Unix-like / VT-enabled Windows */
    /* We'll draw a left pole "[] " then a block area with red (top) and grey (bottom) backgrounds */
    int inner = BOX_WIDTH - 2;
    /* top (red) */
    for (int r = 0; r < H; ++r) {
        putchar('|');
        for (int i = 0; i < inner; ++i) putchar(' '); /* clear line inside box */
        puts("|");
    }
    /* To keep consistent box framing, we will print the colored rows WITHOUT the box itself
       so caller should have printed header and footer lines appropriately.
       Instead, we'll just print lines mimicking what's in screenshot: "[] <color-block>".
    */
    for (int r = 0; r < H; ++r) {
        /* left '[] ' */
        printf("[] ");
        /* red background: use escape code 41 */
        printf("\x1b[41m");
        for (int j = 0; j < FLAG_BLOCK_WIDTH; ++j) putchar(' ');
        printf("\x1b[0m");
        putchar('\n');
    }
    for (int r = 0; r < H; ++r) {
        printf("[] ");
        /* gray-ish background: use 100 (bright black/bg) or 47 for white */
        /* We'll use 100 (bright black / grey) if supported */
        printf("\x1b[100m");
        for (int j = 0; j < FLAG_BLOCK_WIDTH; ++j) putchar(' ');
        printf("\x1b[0m");
        putchar('\n');
    }
    /* pole */
    for (int r = 0; r < H; ++r) {
        puts("[]");
    }
}

/* ASCII/uncolored fallback using block characters */
static void draw_flag_ascii(int H) {
    const char *top_blk = "█"; /* full block */
    const char *bot_blk = "░"; /* light shade */
    /* fallback to '#' and '-' if those glyphs don't render nicely */
    /* Uncomment fallback if needed:
       top_blk = "#"; bot_blk = "-";
    */

    for (int r = 0; r < H; ++r) {
        printf("[] ");
        for (int j = 0; j < FLAG_BLOCK_WIDTH; ++j) fputs(top_blk, stdout);
        putchar('\n');
    }
    for (int r = 0; r < H; ++r) {
        printf("[] ");
        for (int j = 0; j < FLAG_BLOCK_WIDTH; ++j) fputs(bot_blk, stdout);
        putchar('\n');
    }
    for (int r = 0; r < H; ++r) {
        puts("[]");
    }
}

/* Draw flag, picks colored or ascii based on SUPPORTS_ANSI */
static void draw_flag(int H) {
    if (SUPPORTS_ANSI) draw_flag_colored(H);
    else draw_flag_ascii(H);
}

/* -------- Features: Login, RPS, Flag, Menu -------- */

static int login_user(void) {
    char user[64], pass[64];
    boxed_prompt("=== LOGIN ===", "Masukkan username:", user, sizeof(user));
    boxed_prompt("=== LOGIN ===", "Masukkan password:", pass, sizeof(pass));
    if (strcmp(user, USERNAME) == 0 && strcmp(pass, PASSWORD) == 0) {
        print_top_border(); print_empty_line(); print_centered_line("Login berhasil!"); print_empty_line(); print_bottom_border();
        loading_bar_inplace("Initializing Program", 800);
        return 1;
    } else {
        print_top_border(); print_centered_line("Username / Password salah!"); print_bottom_border();
        return 0;
    }
}

/* Kasir placeholder */
static void option_kasir(void) {
    print_top_border(); print_empty_line(); print_centered_line("=== KASIR ==="); print_empty_line();
    print_centered_line("(Fitur Kasir belum diimplementasikan)");
    print_empty_line(); print_bottom_border();
    msleep(500);
}

/* Batu-Gunting-Kertas */
static void option_rps(void) {
    char buf[64];
    int user, comp;
    const char *names[] = {"", "Batu", "Gunting", "Kertas"};
    srand((unsigned)time(NULL));

    do {
        print_top_border(); print_empty_line(); print_centered_line("=== BATU GUNTING KERTAS ==="); print_empty_line();
        print_centered_line("1. Batu"); print_centered_line("2. Gunting"); print_centered_line("3. Kertas"); print_empty_line();
        print_bottom_border();

        boxed_prompt("Pilih", "Masukkan pilihan (1-3):", buf, sizeof(buf));
        if (sscanf(buf, "%d", &user) != 1 || user < 1 || user > 3) {
            print_top_border(); print_centered_line("Pilihan tidak valid!"); print_bottom_border();
            continue;
        }

        /* in-place mini-loading */
        loading_bar_inplace("Komputer memilih", 700);
        comp = (rand() % 3) + 1;

        char l1[80], l2[80];
        snprintf(l1, sizeof(l1), "Kamu memilih    : %s", names[user]);
        snprintf(l2, sizeof(l2), "Komputer memilih: %s", names[comp]);

        print_top_border();
        print_centered_line(l1);
        print_centered_line(l2);

        if (user == comp) print_centered_line("Hasil: SERI!");
        else if ((user == 1 && comp == 2) || (user == 2 && comp == 3) || (user == 3 && comp == 1))
            print_centered_line("Hasil: KAMU MENANG!");
        else
            print_centered_line("Hasil: KAMU KALAH!");

        print_bottom_border();

    } while (boxed_prompt_yesno("Main lagi?", "Ingin bermain lagi? (Y/N):"));
}

/* Bendera option */
static void option_bendera(void) {
    int H;
    while (1) {
        H = boxed_prompt_int("=== BENDERA ===", "Masukkan tinggi tiap bagian (bilangan bulat > 0):");
        if (H > 0) break;
        print_top_border(); print_centered_line("Tinggi harus > 0"); print_bottom_border();
    }

    /* Print header box and then the flag lines */
    print_top_border(); print_empty_line(); print_centered_line("Menampilkan bendera:"); print_empty_line(); print_bottom_border();
    draw_flag(H);

    print_top_border(); print_centered_line("Selesai menampilkan bendera."); print_bottom_border();

    if (boxed_prompt_yesno("Ulangi Bendera?", "Ingin mencetak lagi? (Y/N):")) option_bendera();
}

/* Author placeholder */
static void option_author(void) {
    print_top_border(); print_empty_line(); print_centered_line("=== AUTHOR ==="); print_empty_line();
    print_centered_line("Program by:...."); print_empty_line(); print_bottom_border();
}

/* Main menu loop */
static void main_menu(void) {
    char buf[64];
    int choice;
    while (1) {
        print_top_border(); print_empty_line(); print_centered_line("=== MAIN MENU ==="); print_empty_line();
        print_centered_line("1. Kasir"); print_centered_line("2. Batu Gunting Kertas"); print_centered_line("3. Bendera");
        print_centered_line("4. Author"); print_centered_line("5. Exit"); print_empty_line(); print_bottom_border();

        boxed_prompt("Menu", "Masukkan pilihan (1-5):", buf, sizeof(buf));
        if (sscanf(buf, "%d", &choice) != 1) { print_top_border(); print_centered_line("Pilihan tidak valid!"); print_bottom_border(); continue; }

        switch (choice) {
            case 1: option_kasir(); break;
            case 2: option_rps(); break;
            case 3: option_bendera(); break;
            case 4: option_author(); break;
            case 5:
                print_top_border(); print_empty_line(); print_centered_line("Terima kasih telah menggunakan program ini!"); print_empty_line(); print_bottom_border();
                return;
            default:
                print_top_border(); print_centered_line("Pilihan tidak valid! Masukkan 1-5."); print_bottom_border();
        }
    }
}

/* -------- main -------- */
int main(void) {
    enable_terminal_features(); /* set SUPPORTS_ANSI as appropriate */

    /* initial modern loading (one box + in-place bar) */
    loading_bar_inplace("Initializing Program", 900);

    if (login_user()) {
        main_menu();
    }
    return 0;
}
