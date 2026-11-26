#include <GLFW/glfw3.h> // Library untuk membuat window dan mengatur input keyboard
#include <iostream>   // Library untuk menampilkan output ke console
#include <vector>     // Library untuk menyimpan banyak objek peluru
#include <cstdlib>    // Library untuk fungsi angka acak rand()
#include <ctime>      // Library untuk mengambil waktu sebagai random seed
#include <cmath>      // Library untuk fungsi matematika seperti fmod()
#include <string>     // Library untuk menggunakan tipe data string

// Ukuran window game
const int WIDTH = 800;
const int HEIGHT = 600;

// Posisi dan ukuran mobil pemain
float carX = 375.0f;       // Posisi horizontal mobil
float carY = 60.0f;        // Posisi vertikal mobil
float carWidth = 50.0f;    // Lebar mobil
float carHeight = 90.0f;   // Tinggi mobil

float carSpeed = 350.0f;   // Kecepatan pergerakan mobil
float carShakeTimer = 0.0f;
float carShakeOffset = 0.0f;

// Pengaturan garis jalan yang bergerak
float roadLineY = 0.0f;    // Posisi awal garis jalan
float roadSpeed = 200.0f;  // Kecepatan gerakan garis jalan

// Status permainan
bool gameOver = false;     // Menandakan apakah permainan sudah berakhir
bool gameStarted = false;  // Menandakan apakah permainan sudah dimulai

// Struct untuk menyimpan informasi setiap peluru
struct Bullet {
    float x;      // Posisi horizontal peluru
    float y;      // Posisi vertikal peluru
    float speed;  // Kecepatan gerak peluru
};

// Vector untuk menyimpan semua peluru yang muncul
std::vector<Bullet> bullets;

// Pengaturan waktu kemunculan peluru
float spawnTimer = 0.0f;      // Menghitung waktu kemunculan peluru
float spawnInterval = 1.0f;   // Peluru muncul setiap 1 detik

float lastFrame = 0.0f;       // Menyimpan waktu frame sebelumnya


// =========================================================
// FUNGSI GAMBAR DASAR
// =========================================================

// Menggambar persegi panjang dengan warna dan transparansi
void drawRectangle(float x, float y, float width, float height,
    float r, float g, float b, float a = 1.0f)
{
    glColor4f(r, g, b, a); // Mengatur warna merah, hijau, biru, dan transparansi

    glBegin(GL_QUADS); // Memulai proses menggambar persegi empat
    glVertex2f(x, y); // Titik kiri bawah
    glVertex2f(x + width, y); // Titik kanan bawah
    glVertex2f(x + width, y + height); // Titik kanan atas
    glVertex2f(x, y + height); // Titik kiri atas
    glEnd(); // Mengakhiri proses menggambar
}

// Menggambar garis tepi berbentuk persegi panjang
void drawOutline(float x, float y, float width, float height,
    float r, float g, float b, float lineWidth = 1.0f)
{
    glLineWidth(lineWidth); // Mengatur ketebalan garis
    glColor3f(r, g, b); // Mengatur warna garis

    glBegin(GL_LINE_LOOP); // Menggambar garis yang saling terhubung
    glVertex2f(x, y); // Titik kiri bawah
    glVertex2f(x + width, y); // Titik kanan bawah
    glVertex2f(x + width, y + height); // Titik kanan atas
    glVertex2f(x, y + height); // Titik kiri atas
    glEnd(); // Mengakhiri gambar garis

    glLineWidth(1.0f); // Mengembalikan ketebalan garis ke ukuran normal
}

// Menggambar satu garis lurus
void drawLine(float x1, float y1, float x2, float y2,
    float r, float g, float b, float lineWidth = 1.0f)
{
    glLineWidth(lineWidth); // Mengatur ketebalan garis
    glColor3f(r, g, b); // Mengatur warna garis

    glBegin(GL_LINES); // Memulai proses menggambar garis
    glVertex2f(x1, y1); // Menentukan titik awal garis
    glVertex2f(x2, y2); // Menentukan titik akhir garis
    glEnd(); // Mengakhiri gambar garis

    glLineWidth(1.0f); // Mengembalikan ketebalan garis ke normal
}


// =========================================================
// PIXEL FONT UNTUK TULISAN GAME
// =========================================================

// Mengambil pola pixel berdasarkan karakter huruf
const char* getGlyph(char c)
{
    switch (c) // Memeriksa karakter yang diterima
    {
    case 'A': return "01110" "10001" "10001" "11111" "10001" "10001" "10001"; // Pola huruf A
    case 'B': return "11110" "10001" "10001" "11110" "10001" "10001" "11110"; // Pola huruf B
    case 'D': return "11110" "10001" "10001" "10001" "10001" "10001" "11110"; // Pola huruf D
    case 'E': return "11111" "10000" "10000" "11110" "10000" "10000" "11111"; // Pola huruf E
    case 'G': return "01110" "10001" "10000" "10111" "10001" "10001" "01111"; // Pola huruf G
    case 'I': return "01110" "00100" "00100" "00100" "00100" "00100" "01110"; // Pola huruf I
    case 'L': return "10000" "10000" "10000" "10000" "10000" "10000" "11111"; // Pola huruf L
    case 'M': return "10001" "11011" "10101" "10101" "10001" "10001" "10001"; // Pola huruf M
    case 'N': return "10001" "11001" "10101" "10011" "10001" "10001" "10001"; // Pola huruf N
    case 'O': return "01110" "10001" "10001" "10001" "10001" "10001" "01110"; // Pola huruf O
    case 'P': return "11110" "10001" "10001" "11110" "10000" "10000" "10000"; // Pola huruf P
    case 'R': return "11110" "10001" "10001" "11110" "10100" "10010" "10001"; // Pola huruf R
    case 'S': return "01111" "10000" "10000" "01110" "00001" "00001" "11110"; // Pola huruf S
    case 'T': return "11111" "00100" "00100" "00100" "00100" "00100" "00100"; // Pola huruf T
    case 'U': return "10001" "10001" "10001" "10001" "10001" "10001" "01110"; // Pola huruf U
    case 'V': return "10001" "10001" "10001" "10001" "10001" "01010" "00100"; // Pola huruf V
    default:  return nullptr; // Mengembalikan kosong jika karakter tidak tersedia
    }
}

// Menghitung lebar tulisan berdasarkan jumlah karakter dan ukuran pixel
float textWidth(const std::string& text, float px)
{
    return text.size() * 6 * px - px; // Menghitung total lebar tulisan
}

// Menggambar tulisan menggunakan kumpulan kotak kecil
void drawTextPixel(const std::string& text, float x, float y, float px,
    float r, float g, float b)
{
    for (size_t i = 0; i < text.size(); i++) // Mengulang setiap karakter dalam tulisan
    {
        const char* glyph = getGlyph(text[i]); // Mengambil pola pixel karakter

        if (glyph) // Memeriksa apakah pola karakter tersedia
        {
            for (int row = 0; row < 7; row++) // Mengulang 7 baris pixel
            {
                for (int col = 0; col < 5; col++) // Mengulang 5 kolom pixel
                {
                    if (glyph[row * 5 + col] == '1') // Menggambar hanya pixel bernilai 1
                    {
                        drawRectangle(x + col * px,
                            y + (6 - row) * px,
                            px, px, r, g, b); // Menggambar kotak pixel sesuai posisi
                    }
                }
            }
        }

        x += 6 * px; // Menggeser posisi untuk karakter berikutnya
    }
}

// Menggambar tulisan tepat di tengah berdasarkan posisi horizontal
void drawTextCentered(const std::string& text, float centerX, float y,
    float px, float r, float g, float b)
{
    float x = centerX - textWidth(text, px) / 2.0f; // Menghitung posisi awal agar tulisan berada di tengah
    drawTextPixel(text, x, y, px, r, g, b); // Menggambar tulisan
}


// =========================================================
// FUNGSI MENGGAMBAR JALAN
// =========================================================

void drawRoad()
{
    // Menggambar area pinggir jalan
    drawRectangle(0, 0, WIDTH, HEIGHT, 0.75f, 0.75f, 0.75f);

    // Menggambar jalan raya berwarna abu-abu gelap
    drawRectangle(100, 0, 600, HEIGHT, 0.12f, 0.12f, 0.12f);

    // Menggambar garis putih di kedua sisi jalan
    drawRectangle(100, 0, 8, HEIGHT, 1.0f, 1.0f, 1.0f);
    drawRectangle(692, 0, 8, HEIGHT, 1.0f, 1.0f, 1.0f);

    // Menggambar garis putus-putus di tengah jalan
    for (int i = 0; i < 6; i++) // Mengulang sebanyak 6 garis
    {
        float y = i * 120 + roadLineY; // Menghitung posisi setiap garis
        drawRectangle(396, y, 8, 60, 1.0f, 1.0f, 1.0f); // Menggambar garis putih
    }
}


// =========================================================
// FUNGSI MENGGAMBAR MOBIL
// =========================================================

void drawCar()
{
    float x = carX + carShakeOffset;
    float y = carY;

    // Menggambar empat roda mobil
    drawRectangle(x - 5, y + 10, 7, 20, 0.05f, 0.05f, 0.05f);
    drawRectangle(x + carWidth - 2, y + 10, 7, 20, 0.05f, 0.05f, 0.05f);
    drawRectangle(x - 5, y + 58, 7, 20, 0.05f, 0.05f, 0.05f);
    drawRectangle(x + carWidth - 2, y + 58, 7, 20, 0.05f, 0.05f, 0.05f);

    // Menggambar spion kanan dan kiri
    drawRectangle(x - 8, y + 56, 8, 8, 0.5f, 0.5f, 0.5f);
    drawRectangle(x + carWidth, y + 56, 8, 8, 0.5f, 0.5f, 0.5f);

    // Menggambar bodi utama mobil
    drawRectangle(x, y, carWidth, carHeight, 0.85f, 0.85f, 0.85f);

    // Menggambar kaca depan dan kaca belakang
    drawRectangle(x + 7, y + 58, 36, 16, 0.25f, 0.25f, 0.25f);
    drawRectangle(x + 7, y + 10, 36, 12, 0.25f, 0.25f, 0.25f);

    // Menggambar garis pintu mobil
    drawOutline(x + 3, y + 26, carWidth - 6, 28, 0.3f, 0.3f, 0.3f, 1.5f);

    // Menggambar garis pemisah pintu kanan dan kiri
    drawLine(x + carWidth / 2, y + 26, x + carWidth / 2, y + 54,
        0.3f, 0.3f, 0.3f, 1.5f);
}


// =========================================================
// FUNGSI PELURU
// =========================================================

// Menggambar bentuk peluru
void drawBullet(const Bullet& bullet)
{
    drawRectangle(bullet.x, bullet.y, 12, 22, 1.0f, 1.0f, 1.0f); // Badan peluru
    drawRectangle(bullet.x + 3, bullet.y + 18, 6, 4, 0.55f, 0.55f, 0.55f); // Bagian kepala peluru
    drawOutline(bullet.x, bullet.y, 12, 22, 0.0f, 0.0f, 0.0f); // Garis tepi peluru
}

// Membuat peluru baru dengan posisi dan kecepatan acak
void spawnBullet()
{
    Bullet bullet; // Membuat objek peluru baru

    bullet.x = 120 + rand() % 560; // Menentukan posisi horizontal secara acak
    bullet.y = HEIGHT; // Menempatkan peluru di bagian atas layar
    bullet.speed = 250 + rand() % 100; // Menentukan kecepatan peluru secara acak

    bullets.push_back(bullet); // Menambahkan peluru ke dalam vector
}

// Memeriksa apakah peluru bertabrakan dengan mobil
bool checkCollision(const Bullet& bullet)
{
    float bulletWidth = 12; // Lebar peluru
    float bulletHeight = 22; // Tinggi peluru

    return (
        carX < bullet.x + bulletWidth && // Memeriksa sisi kiri mobil dengan sisi kanan peluru
        carX + carWidth > bullet.x && // Memeriksa sisi kanan mobil dengan sisi kiri peluru
        carY < bullet.y + bulletHeight && // Memeriksa bagian bawah mobil dengan bagian atas peluru
        carY + carHeight > bullet.y // Memeriksa bagian atas mobil dengan bagian bawah peluru
        ); // Jika semua kondisi benar, berarti terjadi tabrakan
}


// =========================================================
// FUNGSI UI (TAMPILAN ANTARMUKA GAME)
// =========================================================

// Menggambar panel gelap untuk layar awal dan Game Over
void drawOverlayPanel(float borderR, float borderG, float borderB)
{
    // Menggelapkan seluruh layar menggunakan transparansi
    drawRectangle(0, 0, WIDTH, HEIGHT, 0.0f, 0.0f, 0.0f, 0.65f);

    // Menentukan ukuran panel
    float panelW = 500;
    float panelH = 220;

    // Menghitung posisi panel agar berada di tengah layar
    float panelX = (WIDTH - panelW) / 2;
    float panelY = (HEIGHT - panelH) / 2;

    // Menggambar panel dengan warna gelap
    drawRectangle(panelX, panelY, panelW, panelH, 0.08f, 0.08f, 0.08f, 0.95f);

    // Menggambar garis tepi panel sesuai warna yang diberikan
    drawOutline(panelX, panelY, panelW, panelH,
        borderR, borderG, borderB, 4.0f);
}

// Mengatur tampilan layar awal dan layar Game Over
void drawUI()
{
    float cx = WIDTH / 2.0f; // Menentukan titik tengah horizontal layar
    float cy = HEIGHT / 2.0f; // Menentukan titik tengah vertikal layar

    // Membuat tulisan berkedip menggunakan waktu game
    bool blink = fmod(glfwGetTime(), 1.0) < 0.6;

    if (!gameStarted) // Jika permainan belum dimulai
    {
        drawOverlayPanel(1.0f, 0.85f, 0.2f); // Menggambar panel dengan garis kuning

        drawTextCentered("BULLET DRIVE", cx, cy + 20, 7, 1.0f, 0.85f, 0.2f); // Menampilkan judul game

        if (blink) // Memeriksa apakah tulisan sedang dalam kondisi terlihat
            drawTextCentered("PRESS ENTER", cx, cy - 60, 4, 1.0f, 1.0f, 1.0f); // Menampilkan instruksi mulai
    }
    else if (gameOver) // Jika permainan sudah berakhir
    {
        drawOverlayPanel(0.9f, 0.1f, 0.1f); // Menggambar panel dengan garis merah

        drawTextCentered("GAME OVER", cx, cy + 15, 8, 0.95f, 0.15f, 0.15f); // Menampilkan tulisan Game Over

        if (blink) // Memeriksa kondisi kedipan tulisan
            drawTextCentered("PRESS ENTER", cx, cy - 60, 4, 1.0f, 1.0f, 1.0f); // Menampilkan instruksi mengulang game
    }
}


// =========================================================
// FUNGSI LOGIKA GAME
// =========================================================

// Mengatur semua pergerakan dan proses permainan
void updateGame(float deltaTime)
{
    if (!gameStarted || gameOver) // Jika game belum dimulai atau sudah berakhir
        return; // Menghentikan proses update game

    GLFWwindow* window = glfwGetCurrentContext(); // Mengambil window game yang sedang aktif

    // Mengatur pergerakan mobil ke kiri
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS ||
        glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
    {
        carX -= carSpeed * deltaTime; // Mengurangi posisi X agar mobil bergerak ke kiri
    }

    // Mengatur pergerakan mobil ke kanan
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS ||
        glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
    {
        carX += carSpeed * deltaTime; // Menambah posisi X agar mobil bergerak ke kanan
    }

    // Membatasi pergerakan mobil agar tidak keluar dari jalan
    if (carX < 110)
    {
        carX = 110;
        carShakeTimer = 0.18f;
    }

    if (carX > 640)
    {
        carX = 640;
        carShakeTimer = 0.18f;
    }

    // Mengatur efek getaran mobil
    if (carShakeTimer > 0.0f)
    {
        carShakeTimer -= deltaTime;
        carShakeOffset = sin(glfwGetTime() * 80.0f) * 4.0f;
    }
    else
    {
        carShakeTimer = 0.0f;
        carShakeOffset = 0.0f;
    }

    // Menggerakkan garis jalan ke bawah
    roadLineY -= roadSpeed * deltaTime;

    // Jika garis sudah melewati batas bawah, posisinya dikembalikan
    if (roadLineY <= -120)
        roadLineY = 0;

    // Menghitung waktu untuk memunculkan peluru
    spawnTimer += deltaTime;

    // Jika waktu sudah mencapai interval kemunculan peluru
    if (spawnTimer >= spawnInterval)
    {
        spawnBullet(); // Membuat peluru baru
        spawnTimer = 0.0f; // Mengatur ulang timer
    }

    // Mengatur pergerakan dan tabrakan setiap peluru
    for (size_t i = 0; i < bullets.size(); i++)
    {
        bullets[i].y -= bullets[i].speed * deltaTime; // Menggerakkan peluru ke bawah

        if (checkCollision(bullets[i])) // Memeriksa tabrakan peluru dengan mobil
        {
            gameOver = true; // Mengakhiri permainan jika terjadi tabrakan
        }
    }

    // Menghapus peluru yang sudah keluar dari layar
    for (size_t i = 0; i < bullets.size();)
    {
        if (bullets[i].y < -30) // Memeriksa apakah peluru sudah melewati layar
            bullets.erase(bullets.begin() + i); // Menghapus peluru dari vector
        else
            i++; // Berpindah ke peluru berikutnya
    }
}

// Mengatur ulang kondisi game ketika pemain ingin bermain kembali
void resetGame()
{
    carX = 375.0f; // Mengembalikan posisi horizontal mobil
    carY = 60.0f; // Mengembalikan posisi vertikal mobil

    roadLineY = 0.0f; // Mengembalikan posisi garis jalan

    bullets.clear(); // Menghapus semua peluru yang tersisa

    spawnTimer = 0.0f; // Mengatur ulang waktu kemunculan peluru

    gameOver = false; // Menghilangkan status Game Over
    gameStarted = true; // Mengaktifkan kembali permainan

    carShakeTimer = 0.0f;
    carShakeOffset = 0.0f;
}

// Mengatur tindakan ketika pemain menekan tombol keyboard
void keyCallback(GLFWwindow* window, int key, int scancode,
    int action, int mods)
{
    // Jika tombol ESC ditekan
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, true); // Menutup window game
    }

    // Jika tombol ENTER ditekan
    if (key == GLFW_KEY_ENTER && action == GLFW_PRESS)
    {
        if (!gameStarted || gameOver) // Jika game belum dimulai atau sudah Game Over
        {
            resetGame(); // Memulai atau mengulang permainan
        }
    }
}


// =========================================================
// FUNGSI UTAMA PROGRAM
// =========================================================

int main()
{
    srand(static_cast<unsigned int>(time(0))); // Mengatur random seed agar angka acak bervariasi

    if (!glfwInit()) // Menginisialisasi library GLFW
    {
        std::cout << "GLFW initialization failed!" << std::endl; // Menampilkan pesan jika gagal
        return -1; // Menghentikan program
    }

    // Membuat window game dengan ukuran dan judul yang ditentukan
    GLFWwindow* window = glfwCreateWindow(
        WIDTH, HEIGHT, "BULLET DRIVE", NULL, NULL
    );

    if (!window) // Memeriksa apakah window berhasil dibuat
    {
        std::cout << "Window creation failed!" << std::endl; // Menampilkan pesan kesalahan
        glfwTerminate(); // Menghentikan GLFW
        return -1; // Menghentikan program
    }

    glfwMakeContextCurrent(window); // Menjadikan window sebagai konteks OpenGL yang aktif
    glfwSetKeyCallback(window, keyCallback); // Menghubungkan input keyboard dengan fungsi callback

    // Mengaktifkan transparansi untuk tampilan panel
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glMatrixMode(GL_PROJECTION); // Memilih mode proyeksi
    glLoadIdentity(); // Mengatur ulang matriks proyeksi
    glOrtho(0, WIDTH, 0, HEIGHT, -1, 1); // Mengatur koordinat 2D sesuai ukuran window

    glMatrixMode(GL_MODELVIEW); // Memilih mode model view
    glLoadIdentity(); // Mengatur ulang matriks model view

    // Perulangan utama game (Game Loop)
    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = static_cast<float>(glfwGetTime()); // Mengambil waktu frame saat ini
        float deltaTime = currentFrame - lastFrame; // Menghitung selisih waktu antar-frame
        lastFrame = currentFrame; // Menyimpan waktu frame saat ini untuk perhitungan berikutnya

        glClear(GL_COLOR_BUFFER_BIT); // Membersihkan layar sebelum menggambar frame baru
        glLoadIdentity(); // Mengatur ulang matriks sebelum proses menggambar

        updateGame(deltaTime); // Memperbarui pergerakan dan logika permainan

        drawRoad(); // Menggambar jalan
        drawCar(); // Menggambar mobil pemain

        // Menggambar seluruh peluru yang tersimpan di vector
        for (const Bullet& bullet : bullets)
        {
            drawBullet(bullet); // Menggambar setiap peluru
        }

        drawUI(); // Menggambar tampilan layar awal atau Game Over

        glfwSwapBuffers(window); // Menampilkan hasil gambar ke layar
        glfwPollEvents(); // Memeriksa dan memproses input keyboard serta event window
    }

    glfwTerminate(); // Membersihkan dan menghentikan GLFW

    return 0; // Menandakan program selesai dengan normal
}