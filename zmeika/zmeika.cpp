#include <iostream>
#include <windows.h>
#include <conio.h>
#include <cstdlib>
#include <ctime>

struct Node {
    int x, y;
    Node* next;
    Node(int x, int y) : x(x), y(y), next(nullptr) {}
};

enum eDirection { RIGHT, LEFT, UP, DOWN };

class Game {
public:
    eDirection dir = RIGHT;
    bool gameover = false;
    Node* head = nullptr;
    Node* tail = nullptr;
    int width = 25;
    int height = 15;
    int foodX, foodY;

    Game() {
        head = new Node(width / 2, height / 2);
        tail = head;
        generateFood();
    }

    ~Game() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void generateFood() {
        do {
            foodX = rand() % (width - 2) + 1;
            foodY = rand() % (height - 2) + 1;
        } while (isOnSnake(foodX, foodY));
    }

    bool isOnSnake(int x, int y) {
        Node* current = head;
        while (current) {
            if (current->x == x && current->y == y)
                return true;
            current = current->next;
        }
        return false;
    }

    void addTail() {
        Node* newNode = new Node(tail->x, tail->y);
        tail->next = newNode;
        tail = newNode;
    }

    void moveSnake() {
        if (gameover) return;

        int prevX = head->x;
        int prevY = head->y;

        switch (dir) {
        case UP:    head->y--; break;
        case RIGHT: head->x++; break;
        case DOWN:  head->y++; break;
        case LEFT:  head->x--; break;
        }
        if (head->x <= 0 || head->x >= width - 1 || head->y <= 0 || head->y >= height - 1) {
            gameover = true;
            return;
        }
        Node* current = head->next;
        while (current) {
            if (current->x == head->x && current->y == head->y) {
                gameover = true;
                return;
            }
            current = current->next;
        }
        current = head->next;
        while (current) {
            int tempX = current->x;
            int tempY = current->y;
            current->x = prevX;
            current->y = prevY;
            prevX = tempX;
            prevY = tempY;
            current = current->next;
        }
        if (head->x == foodX && head->y == foodY) {
            addTail();
            generateFood();
        }
    }

    void input() {
        if (_kbhit()) {
            switch (_getch()) {
            case 'a': if (dir != RIGHT) dir = LEFT; break;
            case 'd': if (dir != LEFT)  dir = RIGHT; break;
            case 'w': if (dir != DOWN)  dir = UP; break;
            case 's': if (dir != UP)    dir = DOWN; break;
            }
        }
    }

    void DrawGame() {
        system("cls");
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                if (x == 0 || x == width - 1 || y == 0 || y == height - 1) {
                    std::cout << "#";
                }
                else if (x == foodX && y == foodY) {
                    std::cout << "*";
                }
                else if (isOnSnake(x, y)) {
                    std::cout << "@";
                }
                else {
                    std::cout << " ";
                }
            }
            std::cout << std::endl;
        }
        std::cout << "Управление: WASD ";
    }
};

int main() {
    srand(time(NULL));
    setlocale(0, "rus");

    Game game;
    while (!game.gameover) {
        game.DrawGame();
        game.input();
        game.moveSnake();
        Sleep(100);
    }

    std::cout << "Игра окончена!\n";
    return 0;
}