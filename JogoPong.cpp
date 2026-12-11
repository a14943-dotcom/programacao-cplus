#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>
#include <cstdlib>

using namespace std;

// ===================== CONFIGURAÇÕES =====================
const int LARGURA = 60;
const int ALTURA  = 25;
const int PADDLE_SIZE = 5;
const int VELOCIDADE_JOGADOR = 2;   // ← Aumentado (antes era 1)
const int VELOCIDADE_IA = 2;        // ← Aumentado (antes era 1)
const int JOGADOR = 0;

// ===================== VARIÁVEIS GLOBAIS =====================
int ballX, ballY;
int ballDirX, ballDirY;
int playerY, computerY;
int scorePlayer = 0, scoreComputer = 0;
bool gameOver = false;

// ===================== FUNÇÕES AUXILIARES =====================
void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void hideCursor() {
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

void drawBorder() {
    // Apenas borda superior e inferior com #
    for (int i = 0; i <= LARGURA + 1; i++) {
        gotoxy(i, 0);          cout << "#";
        gotoxy(i, ALTURA + 1); cout << "#";
    }
}

void drawTitle() {
    string NomeJogador;

    cout << "\nDiga me o seu nome: ";
    cin >> NomeJogador;

    clear;

    gotoxy(LARGURA / 2 - 12, ALTURA + 3);
    cout << "===  P O N G  ===";

    gotoxy(LARGURA / 2 - 22, ALTURA + 4);
    cout << "Jogador " << NomeJogador << ": "<< scorePlayer
        << "     |     Computador: " << scoreComputer;

    gotoxy(LARGURA / 2 - 18, ALTURA + 5);
    cout << " Controlos: W/S ou Setas  |  Q = Sair";
}

void drawPaddle(int x, int y, char ch) {
    for (int i = 0; i < PADDLE_SIZE; i++) {
        gotoxy(x, y + i);
        cout << ch;
    }
}

void clearPaddle(int x, int y) {
    for (int i = 0; i < PADDLE_SIZE; i++) {
        gotoxy(x, y + i);
        cout << " ";
    }
}

void drawBall() {
    gotoxy(ballX, ballY);
    cout << "O";
}

void clearBall() {
    gotoxy(ballX, ballY);
    cout << " ";
}

// ===================== LÓGICA DO JOGO =====================
void resetBall() {
    ballX = LARGURA / 2;
    ballY = ALTURA / 2;
    ballDirX = (rand() % 2 == 0) ? 1 : -1;
    ballDirY = (rand() % 2 == 0) ? 1 : -1;
}

void setup() {
    srand(time(0));
    playerY   = ALTURA / 2 - PADDLE_SIZE / 2;
    computerY = ALTURA / 2 - PADDLE_SIZE / 2;
    resetBall();
    hideCursor();
    system("cls");
    drawBorder();
    drawTitle();
}

void input() {
    if (_kbhit()) {
        char tecla = _getch();

        if (tecla == -32) {                // Teclas especiais (setas)
            tecla = _getch();
            if (tecla == 72 && playerY > 1) {                    // Seta cima
                clearPaddle(1, playerY);
                playerY -= VELOCIDADE_JOGADOR;
                if (playerY < 1) playerY = 1;
            }
            if (tecla == 80 && playerY + PADDLE_SIZE < ALTURA) { // Seta baixo
                clearPaddle(1, playerY);
                playerY += VELOCIDADE_JOGADOR;
                if (playerY + PADDLE_SIZE > ALTURA) playerY = ALTURA - PADDLE_SIZE;
            }
        }
        else {
            if ((tecla == 'w' || tecla == 'W') && playerY > 1) {
                clearPaddle(1, playerY);
                playerY -= VELOCIDADE_JOGADOR;
                if (playerY < 1) playerY = 1;
            }
            if ((tecla == 's' || tecla == 'S') && playerY + PADDLE_SIZE < ALTURA) {
                clearPaddle(1, playerY);
                playerY += VELOCIDADE_JOGADOR;
                if (playerY + PADDLE_SIZE > ALTURA) playerY = ALTURA - PADDLE_SIZE;
            }
            if (tecla == 'q' || tecla == 'Q') {
                gameOver = true;
            }
        }
    }
}

// ===================== INTELIGÊNCIA ARTIFICIAL =====================
void iaComputer() {
    int centroRaquete = computerY + PADDLE_SIZE / 2;

    if (ballY < centroRaquete - 1 && computerY > 1) {
        clearPaddle(LARGURA, computerY);
        computerY -= VELOCIDADE_IA;
        if (computerY < 1) computerY = 1;
    }
    else if (ballY > centroRaquete + 1 && computerY + PADDLE_SIZE < ALTURA) {
        clearPaddle(LARGURA, computerY);
        computerY += VELOCIDADE_IA;
        if (computerY + PADDLE_SIZE > ALTURA) computerY = ALTURA - PADDLE_SIZE;
    }
}

void logic() {
    clearBall();

    // Movimento da bola
    ballX += ballDirX;
    ballY += ballDirY;

    // Colisão com topo e fundo
    if (ballY <= 1 || ballY >= ALTURA) {
        ballDirY = -ballDirY;
    }

    // Colisão com raquete do jogador
    if (ballX == 2) {
        if (ballY >= playerY && ballY < playerY + PADDLE_SIZE) {
            ballDirX = -ballDirX;
        }
    }

    // Colisão com raquete do computador
    if (ballX == LARGURA - 1) {
        if (ballY >= computerY && ballY < computerY + PADDLE_SIZE) {
            ballDirX = -ballDirX;
        }
    }

    // Ponto para o computador
    if (ballX <= 0) {
        scoreComputer++;
        drawTitle();
        resetBall();
        Sleep(600);
    }

    // Ponto para o jogador
    if (ballX >= LARGURA + 1) {
        scorePlayer++;
        drawTitle();
        resetBall();
        Sleep(600);
    }

    // Primeiro a 7 pontos ganha
    if (scorePlayer >= 7 || scoreComputer >= 7) {
        gameOver = true;
    }
}

void draw() {
    drawPaddle(1, playerY, '|');
    drawPaddle(LARGURA, computerY, '|');
    drawBall();
}

// ===================== MAIN =====================
int main() {
    setup();

    while (!gameOver) {
        input();
        iaComputer();
        logic();
        draw();
        Sleep(40);
    }

    // Ecrã final
    system("cls");
    cout << "\n\n";
    cout << "          ================================\n";
    cout << "          |         FIM DE JOGO          |\n";
    cout << "          |            PONG              |\n";
    cout << "          ================================\n\n";
    cout << "               Jogador " << ": "  << scorePlayer << endl;
    cout << "               Computador    : " << scoreComputer << endl << endl;

    if (scorePlayer > scoreComputer)
        cout << "          *** PARABÉNS! GANHASTE! ***\n";
    else
        cout << "          O computador ganhou. Tenta outra vez!\n";

    cout << "\n          Prima qualquer tecla para sair...";
    _getch();

    return 0;
}
