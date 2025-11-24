#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include <conio.h>

/* -------- Function Prototypes -------- */
void optionKasir();
void optionRPS();
void optionBendera();
void optionAuthor();
void nextPrompt();  // New function for "next" prompt

/* -------- Konstanta -------- */
#define MAX_BARANG 13
#define MAKS_BELANJA 50
#define BOX_WIDTH 70
#define USERNAME "admin"
#define PASSWORD "123"
#define MAX_FLAG_HEIGHT 10  // New constant for maximum flag height

/* -------- Struktur Data -------- */
struct Barang {
    int kode;
    char nama[50];
    float harga;
};

struct ItemBelanja {
    int kode;
    int jumlah;
    float subtotal;
};

/* -------- Data Barang -------- */
struct Barang daftar_barang[MAX_BARANG] = {
    {1, "Pepsodent", 10000},
    {2, "Sunsilk", 5000},
    {3, "Masako", 8000},
    {4, "Freshtea", 6700},
    {5, "Kecap ABC", 12000},
    {6, "Marina", 10400},
    {7, "Pantene", 20500},
    {8, "WIPOLL", 20000},
    {9, "Indomie Goreng", 3000},
    {10, "CHITATO", 8600},
    {11, "BIMOLI", 26000},
    {12, "VASELINE", 30000},
    {13, "COCACOLA", 8800}
};

/* -------- Variabel Global -------- */
int sw, sh; // Screen width dan height
struct ItemBelanja keranjang[MAKS_BELANJA];
int jumlah_item = 0;
float total_belanja = 0;

/* -------- Fungsi Helper -------- */
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void updateScreenSize() {
    CONSOLE_SCREEN_BUFFER_INFO cs;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cs);
    sw = cs.srWindow.Right - cs.srWindow.Left + 1;
    sh = cs.srWindow.Bottom - cs.srWindow.Top + 1;
}

void clearScreen() {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), BACKGROUND_INTENSITY);
    system("cls || clear");
}

void beep() {
    Beep(800, 200);
}

void msleep(int ms) {
    Sleep(ms);
}

// New function for "next" prompt
void nextPrompt() {
    updateScreenSize();
    int next_x = (sw - 10) / 2;
    int next_y = sh - 3;  // Adjusted to be closer to the bottom
    
    gotoxy(next_x, next_y);
    printf(">> Next >>");
    
    // Wait for any key press
    _getch();
}

// Fungsi untuk mencari barang berdasarkan kode
int cariBarang(int kode) {
    for (int i = 0; i < MAX_BARANG; i++) {
        if (daftar_barang[i].kode == kode) {
            return i; // Mengembalikan indeks barang
        }
    }
    return -1; // Barang tidak ditemukan
}

// Fungsi untuk menampilkan pesan dalam kotak (menghapus layar)
void showMessage(const char* message, int delay) {
    clearScreen();
    updateScreenSize();
    
    int box_x = (sw - BOX_WIDTH) / 2;
    int box_y = sh / 2 - 2;
    
    // Top border
    gotoxy(box_x, box_y);
    printf("+");
    for (int i = 0; i < BOX_WIDTH - 2; i++) printf("-");
    printf("+");
    
    // Empty line
    gotoxy(box_x, box_y + 1);
    printf("|");
    for (int i = 0; i < BOX_WIDTH - 2; i++) printf(" ");
    printf("|");
    
    // Message line
    gotoxy(box_x, box_y + 2);
    printf("|");
    int left_padding = (BOX_WIDTH - 2 - (int)strlen(message)) / 2;
    for (int i = 0; i < left_padding; i++) printf(" ");
    printf("%s", message);
    for (int i = 0; i < BOX_WIDTH - 2 - left_padding - (int)strlen(message); i++) printf(" ");
    printf("|");
    
    // Empty line
    gotoxy(box_x, box_y + 3);
    printf("|");
    for (int i = 0; i < BOX_WIDTH - 2; i++) printf(" ");
    printf("|");
    
    // Bottom border
    gotoxy(box_x, box_y + 4);
    printf("+");
    for (int i = 0; i < BOX_WIDTH - 2; i++) printf("-");
    printf("+");
    
    if (delay > 0) {
        msleep(delay);
    }
}

// Fungsi untuk menampilkan pesan di posisi tertentu tanpa menghapus layar
void showMessageAt(int x, int y, const char* message, int delay) {
    int box_width = strlen(message) + 10;
    if (box_width < 30) box_width = 30;
    int box_x = x - (box_width / 2);
    
    // Top border
    gotoxy(box_x, y);
    printf("+");
    for (int i = 0; i < box_width - 2; i++) printf("-");
    printf("+");
    
    // Empty line
    gotoxy(box_x, y + 1);
    printf("|");
    for (int i = 0; i < box_width - 2; i++) printf(" ");
    printf("|");
    
    // Message line
    gotoxy(box_x, y + 2);
    printf("|");
    int left_padding = (box_width - 2 - (int)strlen(message)) / 2;
    for (int i = 0; i < left_padding; i++) printf(" ");
    printf("%s", message);
    for (int i = 0; i < box_width - 2 - left_padding - (int)strlen(message); i++) printf(" ");
    printf("|");
    
    // Empty line
    gotoxy(box_x, y + 3);
    printf("|");
    for (int i = 0; i < box_width - 2; i++) printf(" ");
    printf("|");
    
    // Bottom border
    gotoxy(box_x, y + 4);
    printf("+");
    for (int i = 0; i < box_width - 2; i++) printf("-");
    printf("+");
    
    if (delay > 0) {
        msleep(delay);
        // Hapus pesan setelah delay
        for (int i = 0; i < 5; i++) {
            gotoxy(box_x, y + i);
            for (int j = 0; j < box_width; j++) {
                printf(" ");
            }
        }
    }
}

// Fungsi untuk loading bar
void loadingBar(const char* label, int duration_ms) {
    clearScreen();
    updateScreenSize();
    
    int box_x = (sw - BOX_WIDTH) / 2;
    int box_y = sh / 2 - 3;
    
    // Top border
    gotoxy(box_x, box_y);
    printf("+");
    for (int i = 0; i < BOX_WIDTH - 2; i++) printf("-");
    printf("+");
    
    // Empty line
    gotoxy(box_x, box_y + 1);
    printf("|");
    for (int i = 0; i < BOX_WIDTH - 2; i++) printf(" ");
    printf("|");
    
    // Label line
    gotoxy(box_x, box_y + 2);
    printf("|");
    int left_padding = (BOX_WIDTH - 2 - strlen(label)) / 2;
    for (int i = 0; i < left_padding; i++) printf(" ");
    printf("%s", label);
    for (int i = 0; i < BOX_WIDTH - 2 - left_padding - strlen(label); i++) printf(" ");
    printf("|");
    
    // Empty line
    gotoxy(box_x, box_y + 3);
    printf("|");
    for (int i = 0; i < BOX_WIDTH - 2; i++) printf(" ");
    printf("|");
    
    // Bottom border
    gotoxy(box_x, box_y + 4);
    printf("+");
    for (int i = 0; i < BOX_WIDTH - 2; i++) printf("-");
    printf("+");
    
    // Loading bar
    const int total = 100;
    int sleep_ms = duration_ms / total;
    if (sleep_ms < 5) sleep_ms = 5;
    const int bar_width = BOX_WIDTH - 10;
    
    gotoxy(box_x + 5, box_y + 5);
    printf("[");
    for (int i = 0; i < bar_width; i++) printf(" ");
    printf("]");
    
    for (int p = 0; p <= total; ++p) {
        int filled = (p * bar_width) / 100;
        gotoxy(box_x + 6, box_y + 5);
        for (int i = 0; i < filled; ++i) printf("%c", 219);
        for (int i = filled; i < bar_width; ++i) putchar(' ');
        gotoxy(box_x + 6 + bar_width + 2, box_y + 5);
        printf("%3d%%", p);
        fflush(stdout);
        msleep(sleep_ms);
    }
}

// Fungsi untuk input dalam kotak di posisi tertentu
void boxedInputAt(int x, int y, const char* title, const char* prompt, char* out, size_t outlen, int showText) {
    // Hapus area input terlebih dahulu
    for (int i = 0; i < 7; i++) {
        gotoxy(x, y + i);
        for (int j = 0; j < BOX_WIDTH; j++) {
            printf(" ");
        }
    }
    
    // Top border
    gotoxy(x, y);
    printf("+");
    for (int i = 0; i < BOX_WIDTH - 2; i++) printf("-");
    printf("+");
    
    // Empty line
    gotoxy(x, y + 1);
    printf("|");
    for (int i = 0; i < BOX_WIDTH - 2; i++) printf(" ");
    printf("|");
    
    // Title line
    gotoxy(x, y + 2);
    printf("|");
    int left_padding = (BOX_WIDTH - 2 - strlen(title)) / 2;
    for (int i = 0; i < left_padding; i++) printf(" ");
    printf("%s", title);
    for (int i = 0; i < BOX_WIDTH - 2 - left_padding - strlen(title); i++) printf(" ");
    printf("|");
    
    // Empty line
    gotoxy(x, y + 3);
    printf("|");
    for (int i = 0; i < BOX_WIDTH - 2; i++) printf(" ");
    printf("|");
    
    // Prompt line
    gotoxy(x, y + 4);
    printf("|");
    left_padding = (BOX_WIDTH - 2 - strlen(prompt)) / 2;
    for (int i = 0; i < left_padding; i++) printf(" ");
    printf("%s", prompt);
    for (int i = 0; i < BOX_WIDTH - 2 - left_padding - strlen(prompt); i++) printf(" ");
    printf("|");
    
    // Input line
    gotoxy(x, y + 5);
    printf("|");
    for (int i = 0; i < BOX_WIDTH - 2; i++) printf(" ");
    printf("|");
    
    // Bottom border
    gotoxy(x, y + 6);
    printf("+");
    for (int i = 0; i < BOX_WIDTH - 2; i++) printf("-");
    printf("+");
    
    // Posisi input
    int input_x = x + (BOX_WIDTH - 40) / 2;
    int input_y = y + 5;
    
    gotoxy(input_x, input_y);
    printf("> ");
    
    if (showText) {
        // Input biasa with max length protection
        fflush(stdout);
        int i = 0;
        char ch;
        
        while (1) {
            ch = _getch();
            
            if (ch == 13) { // Enter
                out[i] = '\0';
                break;
            } else if (ch == 8 && i > 0) { // Backspace
                i--;
                printf("\b \b");
            } else if (ch >= 32 && i < (int)outlen - 1 && i < BOX_WIDTH - 10) { // Protection for max input
                out[i++] = ch;
                printf("%c", ch);
            }
        }
    } else {
        // Input password with max length protection
        int i = 0;
        char ch;
        
        while (1) {
            ch = _getch();
            
            if (ch == 13) { // Enter
                out[i] = '\0';
                break;
            } else if (ch == 8 && i > 0) { // Backspace
                i--;
                printf("\b \b");
            } else if (ch >= 32 && i < (int)outlen - 1 && i < BOX_WIDTH - 10) { // Protection for max input
                out[i++] = ch;
                printf("*");
            }
        }
    }
}

// Fungsi untuk input integer dalam kotak di posisi tertentu
int boxedInputIntAt(int x, int y, const char* title, const char* prompt) {
    char buf[64];
    int value;
    
    while (1) {
        boxedInputAt(x, y, title, prompt, buf, sizeof(buf), 1);
        if (sscanf(buf, "%d", &value) == 1) {
            return value;
        }
        showMessageAt(x + BOX_WIDTH/2, y + 2, "Input tidak valid: masukkan angka!", 1500);
    }
}

// Fungsi untuk input yes/no dalam kotak di posisi tertentu
int boxedInputYesNoAt(int x, int y, const char* title, const char* prompt) {
    char buf[64];
    
    while (1) {
        boxedInputAt(x, y, title, prompt, buf, sizeof(buf), 1);
        if (buf[0] == 'Y' || buf[0] == 'y') {
            return 1;
        } else if (buf[0] == 'N' || buf[0] == 'n') {
            return 0;
        }
        showMessageAt(x + BOX_WIDTH/2, y + 2, "Input tidak valid: ketik Y atau N", 1500);
    }
}

// Fungsi untuk input dalam kotak (menghapus layar)
void boxedInput(const char* title, const char* prompt, char* out, size_t outlen, int showText) {
    clearScreen();
    updateScreenSize();
    int box_x = (sw - BOX_WIDTH) / 2;
    int box_y = sh / 2 - 4;
    boxedInputAt(box_x, box_y, title, prompt, out, outlen, showText);
}

// Fungsi untuk input integer dalam kotak (menghapus layar)
int boxedInputInt(const char* title, const char* prompt) {
    clearScreen();
    updateScreenSize();
    int box_x = (sw - BOX_WIDTH) / 2;
    int box_y = sh / 2 - 4;
    return boxedInputIntAt(box_x, box_y, title, prompt);
}

// Fungsi untuk input yes/no dalam kotak (menghapus layar)
int boxedInputYesNo(const char* title, const char* prompt) {
    clearScreen();
    updateScreenSize();
    int box_x = (sw - BOX_WIDTH) / 2;
    int box_y = sh / 2 - 4;
    return boxedInputYesNoAt(box_x, box_y, title, prompt);
}

/* -------- Fungsi Login -------- */
int login() {
    char user[64], pass[64];
    int attempts = 0;

    // Add next prompt before login
    nextPrompt();
    
    loadingBar("Memulai Program", 1000);

    while (1) {
        boxedInput("=== LOGIN ===", "Masukkan username:", user, sizeof(user), 1);
        beep();
        boxedInput("=== LOGIN ===", "Masukkan password:", pass, sizeof(pass), 0);
        beep();

        if (strcmp(user, USERNAME) == 0 && strcmp(pass, PASSWORD) == 0) {
            showMessage("Login berhasil!", 1500);
            
            // Add next prompt after successful login
            nextPrompt();
            
            return 1;
        } else {
            attempts++;
            if (attempts >= 3) {
                showMessage("Terlalu banyak percobaan salah. Program akan keluar.", 2000);
                return 0;
            }
            showMessage("Username / Password salah!", 1500);
        }
    }
}

/* -------- Fungsi Menu Utama -------- */
void mainMenu() {
    int choice;

    while (1) {
        clearScreen();
        updateScreenSize();

        int menu_x = (sw - BOX_WIDTH) / 2;
        int menu_y = sh / 2 - 7;

        if (menu_x < 0) menu_x = 0;
        if (menu_y < 0) menu_y = 0;

        // Top border
        gotoxy(menu_x, menu_y);
        printf("+");
        for (int i = 0; i < BOX_WIDTH - 2; i++) printf("-");
        printf("+");

        // Empty line
        gotoxy(menu_x, menu_y + 1);
        printf("|");
        for (int i = 0; i < BOX_WIDTH - 2; i++) printf(" ");
        printf("|");

        // Title line
        gotoxy(menu_x, menu_y + 2);
        printf("|");
        int left_padding = (BOX_WIDTH - 2 - strlen("=== MAIN MENU ===")) / 2;
        for (int i = 0; i < left_padding; i++) printf(" ");
        printf("=== MAIN MENU ===");
        for (int i = 0; i < BOX_WIDTH - 2 - left_padding - strlen("=== MAIN MENU ==="); i++) printf(" ");
        printf("|");

        // Empty line
        gotoxy(menu_x, menu_y + 3);
        printf("|");
        for (int i = 0; i < BOX_WIDTH - 2; i++) printf(" ");
        printf("|");

        // Menu items
        gotoxy(menu_x, menu_y + 4);
        printf("|");
        left_padding = (BOX_WIDTH - 2 - strlen("1. Kasir")) / 2;
        for (int i = 0; i < left_padding; i++) printf(" ");
        printf("1. Kasir");
        for (int i = 0; i < BOX_WIDTH - 2 - left_padding - strlen("1. Kasir"); i++) printf(" ");
        printf("|");

        gotoxy(menu_x, menu_y + 5);
        printf("|");
        left_padding = (BOX_WIDTH - 2 - strlen("2. Batu Gunting Kertas")) / 2;
        for (int i = 0; i < left_padding; i++) printf(" ");
        printf("2. Batu Gunting Kertas");
        for (int i = 0; i < BOX_WIDTH - 2 - left_padding - strlen("2. Batu Gunting Kertas"); i++) printf(" ");
        printf("|");

        gotoxy(menu_x, menu_y + 6);
        printf("|");
        left_padding = (BOX_WIDTH - 2 - strlen("3. Bendera")) / 2;
        for (int i = 0; i < left_padding; i++) printf(" ");
        printf("3. Bendera");
        for (int i = 0; i < BOX_WIDTH - 2 - left_padding - strlen("3. Bendera"); i++) printf(" ");
        printf("|");

        gotoxy(menu_x, menu_y + 7);
        printf("|");
        left_padding = (BOX_WIDTH - 2 - strlen("4. Author")) / 2;
        for (int i = 0; i < left_padding; i++) printf(" ");
        printf("4. Author");
        for (int i = 0; i < BOX_WIDTH - 2 - left_padding - strlen("4. Author"); i++) printf(" ");
        printf("|");

        gotoxy(menu_x, menu_y + 8);
        printf("|");
        left_padding = (BOX_WIDTH - 2 - strlen("5. Exit")) / 2;
        for (int i = 0; i < left_padding; i++) printf(" ");
        printf("5. Exit");
        for (int i = 0; i < BOX_WIDTH - 2 - left_padding - strlen("5. Exit"); i++) printf(" ");
        printf("|");

        // Empty line
        gotoxy(menu_x, menu_y + 9);
        printf("|");
        for (int i = 0; i < BOX_WIDTH - 2; i++) printf(" ");
        printf("|");

        // Bottom border
        gotoxy(menu_x, menu_y + 10);
        printf("+");
        for (int i = 0; i < BOX_WIDTH - 2; i++) printf("-");
        printf("+");

        beep();

        gotoxy(menu_x, menu_y + 11);
        printf("Masukkan pilihan (1-5): ");

        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            choice = 0;
        } else {
            // Clear remaining chars in input buffer after successful scanf
            clearInputBuffer();
        }

        if (choice >= 1 && choice <= 5) {
            switch (choice) {
                case 1: 
                    optionKasir(); 
                    nextPrompt(); // Add next prompt after Kasir
                    break;
                case 2: 
                    optionRPS(); 
                    nextPrompt(); // Add next prompt after RPS
                    break;
                case 3: 
                    optionBendera(); 
                    nextPrompt(); // Add next prompt after Bendera
                    break;
                case 4: 
                    optionAuthor(); 
                    nextPrompt(); // Add next prompt after Author
                    break;
                case 5:
                    // Show thank you message first, then countdown
                    showMessage("Terima kasih telah menggunakan program ini!", 2000);
                    
                    // Add countdown after thank you message
                    clearScreen();
                    updateScreenSize();
                    
                    int countdown_x = (sw - 10) / 2;
                    int countdown_y = sh / 2;
                    
                    for (int i = 3; i > 0; i--) {
                        gotoxy(countdown_x, countdown_y);
                        printf("  %d  ", i);
                        beep();
                        msleep(1000);
                    }
                    
                    return;
            }
        } else {
            showMessage("Pilihan tidak valid! Masukkan 1-5.", 1500);
        }
    }
}

/* -------- Fungsi Kasir -------- */
void tampilkanDaftarBarang() {
    updateScreenSize();
    
    // Menggunakan BOX_WIDTH yang sama dengan menu lainnya untuk konsistensi
    int table_width = BOX_WIDTH - 10;
    int table_x = (sw - table_width) / 2;
    int table_y = 3;
    
    // Header
    gotoxy(table_x, table_y);
    printf("+");
    for (int i = 0; i < table_width - 2; i++) printf("=");
    printf("+");
    
    gotoxy(table_x, table_y + 1);
    printf("|");
    int header_padding = (table_width - 2 - strlen("GROSIR STDIO.H")) / 2;
    for (int i = 0; i < header_padding; i++) printf(" ");
    printf("GROSIR STDIO.H");
    for (int i = 0; i < table_width - 2 - header_padding - strlen("GROSIR STDIO.H"); i++) printf(" ");
    printf("|");
    
    gotoxy(table_x, table_y + 2);
    printf("+");
    for (int i = 0; i < table_width - 2; i++) printf("=");
    printf("+");
    
    // Kolom header
    gotoxy(table_x, table_y + 3);
    printf("| No | Nama Barang               | Harga         |");
    
    gotoxy(table_x, table_y + 4);
    printf("+");
    for (int i = 0; i < table_width - 2; i++) printf("-");
    printf("+");
    
    // Data barang
    for (int i = 0; i < MAX_BARANG; i++) {
        gotoxy(table_x, table_y + 5 + i);
        printf("| %-2d | %-24s | Rp. %-9.0f |",
               daftar_barang[i].kode,
               daftar_barang[i].nama,
               daftar_barang[i].harga);
    }
    
    gotoxy(table_x, table_y + 5 + MAX_BARANG);
    printf("+");
    for (int i = 0; i < table_width - 2; i++) printf("-");
    printf("+");
}

void optionKasir() {
    int kode_barang, jumlah_beli;
    char lanjut_beli = 'y';
    
    // Reset keranjang
    jumlah_item = 0;
    total_belanja = 0;
    
    clearScreen();
    tampilkanDaftarBarang();

    // Posisi untuk input box
    int input_x = (sw - BOX_WIDTH) / 2;
    int input_y = 5 + MAX_BARANG + 2;

    while (toupper(lanjut_beli) == 'Y' && jumlah_item < MAKS_BELANJA) {
        kode_barang = boxedInputIntAt(input_x, input_y, "Input Barang", "Masukkan Kode Barang:");

        int indeks = cariBarang(kode_barang);

        if (indeks != -1) {
            char prompt[100];
            snprintf(prompt, sizeof(prompt), "Masukkan Jumlah Beli (%s):", daftar_barang[indeks].nama);
            jumlah_beli = boxedInputIntAt(input_x, input_y, "Jumlah", prompt);

            if (jumlah_beli <= 0) {
                showMessageAt(input_x + BOX_WIDTH/2, input_y + 2, "Input jumlah tidak valid!", 1500);
                continue;
            }

            keranjang[jumlah_item].kode = kode_barang;
            keranjang[jumlah_item].jumlah = jumlah_beli;
            keranjang[jumlah_item].subtotal = daftar_barang[indeks].harga * jumlah_beli;
            total_belanja += keranjang[jumlah_item].subtotal;
            jumlah_item++;

            showMessageAt(input_x + BOX_WIDTH/2, input_y + 2, "Barang berhasil ditambahkan ke keranjang!", 1000);
        } else {
            showMessageAt(input_x + BOX_WIDTH/2, input_y + 2, "Kode barang tidak ditemukan!", 1500);
        }

        if (jumlah_item < MAKS_BELANJA) {
            if (!boxedInputYesNoAt(input_x, input_y, "Lanjut Belanja?", "Ingin membeli barang lain? (Y/N):")) {
                lanjut_beli = 'n';
            }
        } else {
            showMessageAt(input_x + BOX_WIDTH/2, input_y + 2, "Keranjang sudah penuh. Lanjut ke pembayaran.", 2000);
        }
    }
    
    // Bagian Rincian Belanja
    clearScreen();
    updateScreenSize();
    
    int table_width = BOX_WIDTH - 10;
    int struk_x = (sw - table_width) / 2;
    int struk_y = 3;
    
    // Header
    gotoxy(struk_x, struk_y);
    printf("+");
    for (int i = 0; i < table_width - 2; i++) printf("=");
    printf("+");
    
    gotoxy(struk_x, struk_y + 1);
    printf("|");
    int header_padding = (table_width - 2 - strlen("STRUK BELANJA")) / 2;
    for (int i = 0; i < header_padding; i++) printf(" ");
    printf("STRUK BELANJA");
    for (int i = 0; i < table_width - 2 - header_padding - strlen("STRUK BELANJA"); i++) printf(" ");
    printf("|");
    
    gotoxy(struk_x, struk_y + 2);
    printf("+");
    for (int i = 0; i < table_width - 2; i++) printf("=");
    printf("+");
    
    // Kolom header
    gotoxy(struk_x, struk_y + 3);
    printf("| Nama Barang               | Qty | Harga       | Subtotal     |");
    
    gotoxy(struk_x, struk_y + 4);
    printf("+");
    for (int i = 0; i < table_width - 2; i++) printf("-");
    printf("+");
    
    // Data barang
    for (int i = 0; i < jumlah_item; i++) {
        int idx = cariBarang(keranjang[i].kode);
        if (idx != -1) {
            gotoxy(struk_x, struk_y + 5 + i);
            printf("| %-24s | %-3d | Rp. %-9.0f | Rp. %-9.0f |",
                   daftar_barang[idx].nama,
                   keranjang[i].jumlah,
                   daftar_barang[idx].harga,
                   keranjang[i].subtotal);
        }
    }
    
    gotoxy(struk_x, struk_y + 5 + jumlah_item);
    printf("+");
    for (int i = 0; i < table_width - 2; i++) printf("-");
    printf("+");
    
    // Total
    gotoxy(struk_x, struk_y + 6 + jumlah_item);
    printf("| Total Harga: %-45.0f |", total_belanja);
    
    gotoxy(struk_x, struk_y + 7 + jumlah_item);
    printf("+");
    for (int i = 0; i < table_width - 2; i++) printf("-");
    printf("+");
    
    // Posisi untuk input pembayaran
    int payment_y = struk_y + 8 + jumlah_item;
    
    // Bagian Pembayaran
    float uang_bayar = 0;
    float kembalian = 0;
    
    do {
        uang_bayar = boxedInputIntAt(struk_x, payment_y, "Pembayaran", "Masukkan uang pembeli (Rp.):");
        
        if (uang_bayar < total_belanja) {
            showMessageAt(struk_x + table_width/2, payment_y + 2, "Uang bayar kurang! Mohon masukkan lagi.", 1500);
        }
    } while (uang_bayar < total_belanja);
    
    kembalian = uang_bayar - total_belanja;
    
    // Bagian Output Kembalian
    char kembalian_line[64];
    snprintf(kembalian_line, sizeof(kembalian_line), "Kembalian: Rp. %.2f", kembalian);
    
    showMessage(kembalian_line, 2000);
    showMessage("Terima kasih telah berbelanja!", 2000);
}

/* -------- Fungsi Batu-Gunting-Kertas -------- */
void optionRPS() {
    int user, comp;
    const char *names[] = {"", "Batu", "Gunting", "Kertas"};
    srand((unsigned)time(NULL));
    
    do {
        clearScreen();
        updateScreenSize();
        
        int rps_x = (sw - BOX_WIDTH) / 2;
        int rps_y = sh / 2 - 7;
        
        // Top border
        gotoxy(rps_x, rps_y);
        printf("+");
        for (int i = 0; i < BOX_WIDTH - 2; i++) printf("-");
        printf("+");
        
        // Empty line
        gotoxy(rps_x, rps_y + 1);
        printf("|");
        for (int i = 0; i < BOX_WIDTH - 2; i++) printf(" ");
        printf("|");
        
        // Title line
        gotoxy(rps_x, rps_y + 2);
        printf("|");
        int left_padding = (BOX_WIDTH - 2 - strlen("=== BATU GUNTING KERTAS ===")) / 2;
        for (int i = 0; i < left_padding; i++) printf(" ");
        printf("=== BATU GUNTING KERTAS ===");
        for (int i = 0; i < BOX_WIDTH - 2 - left_padding - strlen("=== BATU GUNTING KERTAS ==="); i++) printf(" ");
        printf("|");
        
        // Empty line
        gotoxy(rps_x, rps_y + 3);
        printf("|");
        for (int i = 0; i < BOX_WIDTH - 2; i++) printf(" ");
        printf("|");
        
        // Menu items
        gotoxy(rps_x, rps_y + 4);
        printf("|");
        left_padding = (BOX_WIDTH - 2 - strlen("1. Batu")) / 2;
        for (int i = 0; i < left_padding; i++) printf(" ");
        printf("1. Batu");
        for (int i = 0; i < BOX_WIDTH - 2 - left_padding - strlen("1. Batu"); i++) printf(" ");
        printf("|");
        
        gotoxy(rps_x, rps_y + 5);
        printf("|");
        left_padding = (BOX_WIDTH - 2 - strlen("2. Gunting")) / 2;
        for (int i = 0; i < left_padding; i++) printf(" ");
        printf("2. Gunting");
        for (int i = 0; i < BOX_WIDTH - 2 - left_padding - strlen("2. Gunting"); i++) printf(" ");
        printf("|");
        
        gotoxy(rps_x, rps_y + 6);
        printf("|");
        left_padding = (BOX_WIDTH - 2 - strlen("3. Kertas")) / 2;
        for (int i = 0; i < left_padding; i++) printf(" ");
        printf("3. Kertas");
        for (int i = 0; i < BOX_WIDTH - 2 - left_padding - strlen("3. Kertas"); i++) printf(" ");
        printf("|");
        
        // Empty line
        gotoxy(rps_x, rps_y + 7);
        printf("|");
        for (int i = 0; i < BOX_WIDTH - 2; i++) printf(" ");
        printf("|");
        
        // Bottom border
        gotoxy(rps_x, rps_y + 8);
        printf("+");
        for (int i = 0; i < BOX_WIDTH - 2; i++) printf("-");
        printf("+");
        
        // Input pilihan di bawah menu
        int input_y = rps_y + 9;
        user = boxedInputIntAt(rps_x, input_y, "Pilih", "Masukkan pilihan (1-3):");
        
        if (user < 1 || user > 3) {
            showMessageAt(rps_x + BOX_WIDTH/2, input_y + 2, "Pilihan tidak valid!", 1500);
            continue;
        }
        
        // Loading
        loadingBar("Komputer memilih", 700);
        comp = (rand() % 3) + 1;
        
        // Hasil
        clearScreen();
        updateScreenSize();
        
        int result_x = (sw - BOX_WIDTH) / 2;
        int result_y = sh / 2 - 4;
        
        // Top border
        gotoxy(result_x, result_y);
        printf("+");
        for (int i = 0; i < BOX_WIDTH - 2; i++) printf("-");
        printf("+");
        
        // Empty line
        gotoxy(result_x, result_y + 1);
        printf("|");
        for (int i = 0; i < BOX_WIDTH - 2; i++) printf(" ");
        printf("|");
        
        // User choice
        char user_choice[50];
        snprintf(user_choice, sizeof(user_choice), "Kamu memilih: %s", names[user]);
        gotoxy(result_x, result_y + 2);
        printf("|");
        left_padding = (BOX_WIDTH - 2 - strlen(user_choice)) / 2;
        for (int i = 0; i < left_padding; i++) printf(" ");
        printf("%s", user_choice);
        for (int i = 0; i < BOX_WIDTH - 2 - left_padding - strlen(user_choice); i++) printf(" ");
        printf("|");
        
        // Computer choice
        char comp_choice[50];
        snprintf(comp_choice, sizeof(comp_choice), "Komputer memilih: %s", names[comp]);
        gotoxy(result_x, result_y + 3);
        printf("|");
        left_padding = (BOX_WIDTH - 2 - strlen(comp_choice)) / 2;
        for (int i = 0; i < left_padding; i++) printf(" ");
        printf("%s", comp_choice);
        for (int i = 0; i < BOX_WIDTH - 2 - left_padding - strlen(comp_choice); i++) printf(" ");
        printf("|");
        
        // Result
        char result[50];
        if (user == comp) {
            strcpy(result, "Hasil: SERI!");
        } else if ((user == 1 && comp == 2) || (user == 2 && comp == 3) || (user == 3 && comp == 1)) {
            strcpy(result, "Hasil: KAMU MENANG!");
        } else {
            strcpy(result, "Hasil: KAMU KALAH!");
        }
        
        gotoxy(result_x, result_y + 4);
        printf("|");
        left_padding = (BOX_WIDTH - 2 - strlen(result)) / 2;
        for (int i = 0; i < left_padding; i++) printf(" ");
        printf("%s", result);
        for (int i = 0; i < BOX_WIDTH - 2 - left_padding - strlen(result); i++) printf(" ");
        printf("|");
        
        // Empty line
        gotoxy(result_x, result_y + 5);
        printf("|");
        for (int i = 0; i < BOX_WIDTH - 2; i++) printf(" ");
        printf("|");
        
        // Bottom border
        gotoxy(result_x, result_y + 6);
        printf("+");
        for (int i = 0; i < BOX_WIDTH - 2; i++) printf("-");
        printf("+");
        
        beep();
        msleep(2000);
        
    } while (boxedInputYesNo("Main lagi?", "Ingin bermain lagi? (Y/N):"));
}

/* -------- Fungsi Bendera -------- */
void optionBendera() {
    int H;
    
    H = boxedInputInt("=== BENDERA ===", "Masukkan tinggi tiap bagian (bilangan bulat > 0):");
    
    if (H <= 0) {
        showMessage("Tinggi harus > 0", 1500);
        optionBendera();
        return;
    }
    
    // Protection for maximum flag height
    if (H > MAX_FLAG_HEIGHT) {
        char msg[100];
        snprintf(msg, sizeof(msg), "Tinggi maksimal adalah %d", MAX_FLAG_HEIGHT);
        showMessage(msg, 1500);
        optionBendera();
        return;
    }
    
    clearScreen();
    updateScreenSize();
    
    // Ensure gray background
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), BACKGROUND_INTENSITY);
    
    int flag_x = (sw - 30) / 2;
    int flag_y = 5;
    
    // Header
    gotoxy(flag_x, flag_y);
    printf("=========================");
    gotoxy(flag_x, flag_y + 1);
    printf("=        BENDERA        =");
    gotoxy(flag_x, flag_y + 2);
    printf("=========================");
    
    // Draw flag
    int pole_x = flag_x + 5;
    int pole_y = flag_y + 4;
    
    // Draw pole
    for (int i = 0; i < H * 3; i++) {
        gotoxy(pole_x, pole_y + i);
        printf("[]");
        msleep(50);
    }
    
    // Draw top part (red)
    for (int i = 0; i < H; i++) {
        gotoxy(pole_x + 2, pole_y + i);
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), BACKGROUND_RED | BACKGROUND_INTENSITY);
        for (int j = 0; j < 20; j++) printf(" ");
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), BACKGROUND_INTENSITY);
        msleep(50);
    }
    
    // Draw bottom part (white)
    for (int i = 0; i < H; i++) {
        gotoxy(pole_x + 2, pole_y + H + i);
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_INTENSITY);
        for (int j = 0; j < 20; j++) printf(" ");
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), BACKGROUND_INTENSITY);
        msleep(50);
    }
    
    beep();
    msleep(1000);
    
    if (boxedInputYesNo("Ulangi Bendera?", "Ingin mencetak lagi? (Y/N):")) {
        optionBendera();
    }
}

/* -------- Fungsi Author dengan Animasi Lingkaran -------- */
void optionAuthor() {
    clearScreen();
    updateScreenSize();

    int author_x = (sw - BOX_WIDTH) / 2;
    int author_y = sh / 2 - 6;

    if (author_x < 0) author_x = 0;
    if (author_y < 0) author_y = 0;

    // Top border
    gotoxy(author_x, author_y);
    printf("+");
    for (int i = 0; i < BOX_WIDTH - 2; i++) printf("-");
    printf("+");

    // Empty line
    gotoxy(author_x, author_y + 1);
    printf("|");
    for (int i = 0; i < BOX_WIDTH - 2; i++) printf(" ");
    printf("|");

    // Title line
    gotoxy(author_x, author_y + 2);
    printf("|");
    int left_padding = (BOX_WIDTH - 2 - strlen("=== AUTHOR ===")) / 2;
    for (int i = 0; i < left_padding; i++) printf(" ");
    printf("=== AUTHOR ===");
    for (int i = 0; i < BOX_WIDTH - 2 - left_padding - strlen("=== AUTHOR ==="); i++) printf(" ");
    printf("|");

    // Empty line
    gotoxy(author_x, author_y + 3);
    printf("|");
    for (int i = 0; i < BOX_WIDTH - 2; i++) printf(" ");
    printf("|");

    // Author info lines
    const char* authors[] = {
        "Program by:",
        "NAMA : Jonathan Firnand Firdaus",
        "NIM  : 672025031",
        "NAMA : Gesang Utomo",
        "NIM  : 672025035",
        "NAMA : Dava Rafael Nugraha",
        "NIM  : 672025038",
        "NAMA : Nicholas Karsono",
        "NIM  : 672025039"
    };
    int num_lines = sizeof(authors) / sizeof(authors[0]);

    for (int i = 0; i < num_lines; i++) {
        gotoxy(author_x, author_y + 4 + i);
        printf("|");
        left_padding = (BOX_WIDTH - 2 - (int)strlen(authors[i])) / 2;
        for (int j = 0; j < left_padding; j++) printf(" ");
        printf("%s", authors[i]);
        for (int j = 0; j < BOX_WIDTH - 2 - left_padding - (int)strlen(authors[i]); j++) printf(" ");
        printf("|");
    }

    // Empty line
    gotoxy(author_x, author_y + 4 + num_lines);
    printf("|");
    for (int i = 0; i < BOX_WIDTH - 2; i++) printf(" ");
    printf("|");

    // Bottom border
    gotoxy(author_x, author_y + 5 + num_lines);
    printf("+");
    for (int i = 0; i < BOX_WIDTH - 2; i++) printf("-");
    printf("+");

    beep();
    msleep(2000);
}
  
/* -------- Fungsi Utama -------- */
int main() {
    // Set console output to CP437 for extended ASCII characters
    SetConsoleOutputCP(437);
    
    // Change background to gray
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), BACKGROUND_INTENSITY);
    system("cls");
    
    // Update screen size
    updateScreenSize();
    
    // Login
    if (login()) {
        mainMenu();
    }
    
    return 0;
}
