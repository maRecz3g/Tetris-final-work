#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <ctime>
using namespace sf;


#include"Figures.h"
#include"Point.h"
#include"Tetromino.h"
#include"Matrix.h"





Tetromino currentShape;

Point a[4], b[4];

Matrix gameMatrix;

const int M = Matrix::M;
const int N = Matrix::N;



// функція перевірки меж стакану!!
bool check()
{
    for (int i = 0; i < 4; i++)
    {
        if (a[i].x < 0 || a[i].x >= N)
            return false;

        if (a[i].y >= M)
            return false;

        if (gameMatrix.field[a[i].y][a[i].x])
            return false;
    }

    return true;
}







/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

int main()
{

    srand(static_cast<unsigned>(time(nullptr)));


    const float TILE_SIZE = 30.f;


    // Створення вікна гри
    RenderWindow window(VideoMode({ 300, 600 }), "Tetris");




    // Створення та завантаження текстури
    Texture texture;
    texture.loadFromFile("D:\\c++\\Tetris SFML\\image\\tiles.png");



    // Створення спрайта на основі текстури
    Sprite sprite(texture);

    // Вирізаємо з текстури квадрат розміром 18×18 пікселів
    sprite.setTextureRect(sf::IntRect({ 0, 0 }, { 18, 18 }));
    sprite.setScale({ TILE_SIZE / 18.f, TILE_SIZE / 18.f });

    /*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
	int dx = 0; // зміщення по горизонталі
    bool rotate = false;
    
    /*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/


	// Таймер для керування швидкістю падіння фігури
    float timer = 0.f;
    float delay = 0.3f;
    
    sf::Clock gameClock;

    
    currentShape.generate();

    for (int i = 0; i < 4; i++)
    {
        a[i] = currentShape.blocks[i];
    }

    int n = currentShape.type;
    int colorNum = currentShape.color;









    /*~~~~~~~~~~~~~~~~~~~~~~~~~~~~isOpen~~~~~~~~~~~~~~~~~~~~~~~~~~*/
    // Головний цикл програми
    while (window.isOpen())
    {
    

        while (auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

			//                                                  Обробка натискань клавіш
            if (const auto* keyEvent =
                event->getIf<sf::Event::KeyPressed>())
            {
                if (keyEvent->code == sf::Keyboard::Key::Left)
                    dx = -1;

                else if (keyEvent->code == sf::Keyboard::Key::Right)
                    dx = 1;

                else if (keyEvent->code == sf::Keyboard::Key::Up)
                    rotate = true;



				//                                                 Збереження гри при натисканні клавіші S
                else if (keyEvent->code == sf::Keyboard::Key::S)
                {
                    std::ofstream save("save.txt");

                    for (int i = 0; i < M; i++)
                    {
                        for (int j = 0; j < N; j++)
                        {
                            save << gameMatrix.field[i][j] << ' ';
                        }

                        save << '\n';
                    }

                    save << gameMatrix.score << '\n';
                }


				//												 Завантаження гри при натисканні клавіші L
                else if (keyEvent->code == sf::Keyboard::Key::L)
                {
                    std::ifstream load("save.txt");

                    for (int i = 0; i < M; i++)
                    {
                        for (int j = 0; j < N; j++)
                        {
                            load >> gameMatrix.field[i][j];
                        }
                    }

                    load >> gameMatrix.score;
                    window.setTitle("Tetris | Score: " + std::to_string(gameMatrix.score));
                }


            }


        }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
                delay = 0.05f;
            else
                delay = 0.3f;



            if (rotate && currentShape.type != 6)
            {
                // запам'ятовуємо старі координати
                for (int i = 0; i < 4; i++)
                    b[i] = a[i];

                Point p = a[1];

                for (int i = 0; i < 4; i++)
                {
                    int x = a[i].y - p.y;
                    int y = a[i].x - p.x;

                    a[i].x = p.x - x;
                    a[i].y = p.y + y;
                }

                if (!check())
                {
                    for (int i = 0; i < 4; i++)
                        a[i] = b[i];
                }

                rotate = false;
            }


		// Рух фігури вліво або вправо
        for (int i = 0; i < 4; i++)
        {
            b[i] = a[i];
            a[i].x += dx;
        }

        if (!check())
        {
            for (int i = 0; i < 4; i++)
                a[i] = b[i];
        }
        
        dx = 0;
		//                                        Падіння фігури вниз
        float time = gameClock.restart().asSeconds();
        timer += time;

        if (timer > delay)
        {
            for (int i = 0; i < 4; i++)
            {
                b[i] = a[i];
                a[i].y++;
            }
            timer = 0;

            if (!check())
            {
                for (int i = 0; i < 4; i++)
                {
                    gameMatrix.field[b[i].y][b[i].x] = colorNum;
                }

                currentShape.generate();

                colorNum = currentShape.color;

                for (int i = 0; i < 4; i++)
                {
                    a[i] = currentShape.blocks[i];
                }

                // Перевірка Game Over
                if (!check())
                {
                    window.close();
                }
            }





        }
        

        //                            Перевірка заповнених ліній
        int k = M - 1;

        for (int i = M - 1; i >= 0; i--)
        {
            int count = 0;

            for (int j = 0; j < N; j++)
            {
                if (gameMatrix.field[i][j])
                    count++;

                gameMatrix.field[k][j] = gameMatrix.field[i][j];
            }

            if (count < N)
            {
                k--;
            }
            else
            {
                gameMatrix.addScore(100);
                std::cout << "Score: " << gameMatrix.score << std::endl;
            }
        }








        /*~~~~~~~~~~~~~~~~~~~~~~~~~~~Window.Clear~~~~~~~~~~~~~~~~~~~~~~~~~~*/

        // Очищення екрана білим кольором
        window.clear(Color(15, 20, 40));

        for (int i = 0; i < M; i++)
        {
            for (int j = 0; j < N; j++)
            {
                if (gameMatrix.field[i][j] == 0)
                    continue;

                sprite.setTextureRect(
                    sf::IntRect(
                        { gameMatrix.field[i][j] * 18, 0 },
                        { 18, 18 }
                    )
                );

                sprite.setPosition({
                    j* TILE_SIZE,
                    i* TILE_SIZE
                    });

                window.draw(sprite);
            }
        }
        sprite.setTextureRect(
            sf::IntRect(
                { colorNum * 18, 0 },
                { 18, 18 }
            )
        );
        // Малювання всіх чотирьох блоків фігури
        for (int i = 0; i < 4; i++)
        {
            // Встановлення позиції блоку
            sprite.setPosition({
                a[i].x * TILE_SIZE,
                a[i].y * TILE_SIZE
                }

            );









            /*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/


            // Відображення блоку на екрані
            window.draw(sprite);
        }

        window.setTitle("Tetris | Score: " + std::to_string(gameMatrix.score)); // Встановлення заголовка вікна з початковим рахунком


        // Оновлення вікна
        window.display();
    }

}
