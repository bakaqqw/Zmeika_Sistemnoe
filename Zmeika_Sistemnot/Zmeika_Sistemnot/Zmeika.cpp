#include <iostream>
#include <conio.h>
#include <windows.h>
#include <clocale>
using namespace std;


	struct SnakeNode {
		int x, y;
		SnakeNode* next;

		SnakeNode(int xPos, int yPos, SnakeNode* n = nullptr) : x(xPos), y(yPos), next(n) {}
	};

	class Snake {
	private: 
		SnakeNode* head;
		SnakeNode* tail;
		char direct;
	public: 
		Snake() {
			head = new SnakeNode(10, 10);
			tail = head;
			direct = 'r';
		}
		void clear() {
			while (head != nullptr) {
				SnakeNode* temp = head;
				head = head->next;
				delete temp;
			}
			tail = nullptr;
		}
		//Когда змейка съедает еду, тело увеличивается
		void addTela(int x, int y) {
			SnakeNode* newNode = new SnakeNode(x, y);
			tail->next = newNode;
			tail = newNode;
		}
		void move() {
			int newX = head->x;
			int newY = head->y;
			switch (direct) {
			case 'w': newY--; 
				break;
			case 's': newY++;
				break;
			case 'a': newX--;
				break;
			case 'd': newX++;
				break;
			}
			//Создание новой головы
			SnakeNode* newHead = new SnakeNode(newX, newY, head);
			head = newHead;
			if (head->next != nullptr) {
				SnakeNode* temp = head;
				while (temp->next != tail) {
					temp = temp->next;
				}
				delete tail;
				tail = temp;
				tail->next = nullptr;
			}
		}
		//Направление
		void setDirect(char newDir) {
			if ((direct == 'w' && newDir != 's') || (direct == 's' && newDir != 'w') || (direct == 'a' && newDir != 'd') || (direct == 'd' && newDir != 'a')) {
				direct = newDir;
			}
		}
		//Проверка столкновения с самим собой
		bool collisionCheck(){
			SnakeNode* current = head->next;
			//Начинаем после головы
			while (current != nullptr) {
				if (head->x == current->x && head->y == current->y) {
					return true;
				}
				current = current->next;
			}
			return false;
		}
		//Проверка на столкновение с границами
		bool collisionwithBorders(int width, int height) {
			return head->x <= 0 || head->x >= width - 1 || head->y <= 0 || head->y >= height - 1;
		}
		//Проверка, находится ли позиция внутри змейки
		bool isPositionInSnake(int x, int y) {
			SnakeNode* current = head;
			while (current != nullptr) {
				if (current->x == x && current->y == y) {
					return true;
				}
				current = current->next;
			}
			return false;
		}
		void getHeadPosition(int& x, int& y) {
			x = head->x;
			y = head->y;
		}
		int getLength() {
			int length = 0;
			SnakeNode* current = head;
			while (current != nullptr) {
				length++;
				current = current->next;
			}
			return length;
		}
		SnakeNode* getHead() {
			return head;
		}
	};
	class Game {
	private: 
		 const int Width = 30;
		 const int Height = 20;

		Snake snake;
		int foodX, foodY;
		int score;
		bool gameover;
	public: 
		Game() : score(0), gameover(false) {
			srand(time(0));
			generateFood();
		}
		void generateFood() {
			do {
				foodX = rand() % (Width - 2) + 1;
				foodY = rand() % (Height - 2) + 1;
			} while (snake.isPositionInSnake(foodX, foodY));
		}
		void draw() {
			system("cls");

			for (int i = 0; i < Width; i++) {
				cout << "#";
			}
			cout << endl;
			for (int y = 0; y < Height; y++) {
				for (int x = 0; x < Width; x++) {
					if (x == 0 || x == Width - 1) {
						cout << "#";
					}
					else if (y == 0 || y == Height - 1) {
						cout << "#";
					}
					else if (x == foodX && y == foodY) {
						cout << "H";
					}
					else if (snake.isPositionInSnake(x, y)) {
						int headX, headY;
						snake.getHeadPosition(headX, headY);
						if (x == headX && y == headY) {
							cout << "O"; //это голова
						}
						else {
							cout << "o";//это тело
						}
					}
					cout << endl;
				}
				//Счёт
				cout << "Score: " << score << endl;
				cout << "Управление: W - вверх, S - вниз, D - право, A - лево, Х - выход" << endl;
			}
		}
		void input() {
			if (_kbhit()) {
				switch (_getch()) {
				case 'w': case 'W': snake.setDirect('w');
					break;
				case 's': case 'S': snake.setDirect('s');
					break;
				case 'd': case 'D': snake.setDirect('d');
					break;
				case 'a': case 'A': snake.setDirect('a');
					break;
				case 'x': case 'X': gameover = true;
					break;
				}
			}
		}
		void update() {
			snake.move();

			if (snake.collisionwithBorders(Width, Height) || snake.collisionCheck()) {
				gameover = true;
				return;
			}
			int headX, headY;
			snake.getHeadPosition(headX, headY);
			if (headX == foodX && headY == foodY) {
				score += 10;
				SnakeNode* tail = snake.getHead();
				while (tail->next != nullptr) {
					tail = tail->next;
				}
				snake.addTela(tail->x, tail->y);
				generateFood();
			}
		}
		void run() {
			while (!gameover) {
				draw();
				input();
				update();
				Sleep(50);
			}
			system("cls");
			cout << "Игра окончена!" << endl;
			cout << "Final Score: " << score << endl;
			cout << "Нажмите чтобы продолжить..." << endl;
			_getch();
		}
	};

	int main() {
		setlocale(LC_ALL, "Russian");
		Game game;
		game.run();
		return 0;
}





























