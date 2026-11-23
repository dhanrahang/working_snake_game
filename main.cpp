#include <iostream>
#include <raylib.h>
#include <deque>
#include <raymath.h>
#include <fstream>
#include <nlohmann/json.hpp>


using namespace std;
using json = nlohmann::json;

Color green = {173, 204, 96, 255};
Color darkGreen = {43, 51,24, 255};

int cellsize = 30;
int cellcount = 25;
int offset = 75;

double lastUpdateTime = 0;

bool ElementInDeque( Vector2 element, deque<Vector2> deque){
    for(unsigned i = 0; i < deque.size(); i++)
    {
        if(Vector2Equals(element, deque[i]))
        {
            return true;
        }
    }
    return false;
}

bool eventTriggered(double interval){
    double currentTime = GetTime();
    if(currentTime - lastUpdateTime >= interval){
        lastUpdateTime = currentTime;
        return true;
        } 
        return false; 
}

class Snake{

    public:
    deque<Vector2> body ={ Vector2{10, 10}, Vector2{9, 10}, Vector2{8,10}};
    Vector2 dirrection = Vector2{1,0};
    bool addSegemnt = false;

    void Draw(){
        for(unsigned i = 0; i < body.size(); i++)
        {
            float x = body[i].x;
            float y = body[i].y;
            Rectangle segment = Rectangle{ offset + x * cellsize, offset + y * cellsize, (float)cellsize, (float)cellsize};
            
            DrawRectangleRounded(segment, 0.79, 6, darkGreen);
        }
    }
    void Update(){
        body.push_front(Vector2Add(body[0], dirrection));
        if(addSegemnt)
        {
            
            addSegemnt = false;
        }
        else
        {
        body.pop_back();
        
        }
        
    }
    void reset(){
        body = { Vector2{10, 10}, Vector2{9, 10}, Vector2{8,10}};
        dirrection = Vector2{1,0};
    }
};

class Food {

public: 
    Vector2 position;
    Texture2D texture;

    Food(deque<Vector2> snakeBody) {
        Image image = LoadImage("F:/working_snake_game/human.png");
        texture = LoadTextureFromImage(image);
        UnloadImage(image);
        position = GenerateRandomPosition(snakeBody);
    }
    ~Food() {
        UnloadTexture(texture);
    }

    void draw()
    {
        DrawTexture(texture, offset + position.x * cellsize, offset + position.y * cellsize,  WHITE);
    }

    Vector2 GenerateRandomCell()
    {
        float x = GetRandomValue(0, cellcount - 1);
        float y = GetRandomValue(0, cellcount - 1);
        return Vector2 {x, y};
    }

    Vector2 GenerateRandomPosition(deque<Vector2> snakeBody)
    {
        Vector2 position = GenerateRandomCell();
        while(ElementInDeque(position, snakeBody))
        {
            position = GenerateRandomCell();
        }
        return position;
    }

}; 

class Game {
    public:
    Snake snake;
    Food food = Food(snake.body);
    bool running = false;
    int score = 0;
    Sound eatSound;
    Sound wallsound;
    int highscore = 0;

    Game(){
        
        InitAudioDevice();
        eatSound = LoadSound("F:/working_snake_game/eat.mp3");
        wallsound = LoadSound("F:/working_snake_game/wall.mp3");
        loadHighScore();
    }
    ~Game(){
        UnloadSound(eatSound);
        UnloadSound(wallsound);
        CloseAudioDevice();
    }

    void Draw(){
        food.draw();
        snake.Draw();   

    }
    void update(){
        if(running){
        snake.Update();
        checkFoodCollision();
        CheckCollisionWithEdge();
        CheckCollisionWithTail();
        }

        
    }
    void checkFoodCollision(){
        if(Vector2Equals(snake.body[0], food.position)){
            snake.addSegemnt = true;
            food.position = food.GenerateRandomPosition(snake.body);
            score++;
            if (score > highscore) {
            highscore = score;
            saveHighScore();
            }
            PlaySound(eatSound);
        }
    }
    void CheckCollisionWithEdge(){
        if(snake.body[0].x < 0 || snake.body[0].x >= cellcount || snake.body[0].y < 0 || snake.body[0].y >= cellcount)
        {
            
            gameOver();
        }
    }
    void gameOver(){
        snake.reset();
        food.position = food.GenerateRandomPosition(snake.body);
        running = false;
        score = 0;
        PlaySound(wallsound);
    }
    void CheckCollisionWithTail(){
        deque<Vector2> headlessBody = snake.body;
        headlessBody.pop_front();
        if(ElementInDeque(snake.body[0], headlessBody)){
            gameOver();
        } 
    }
void loadHighScore() {
    ifstream file("score.json");
    json data;
    file >> data;
    highscore = data["highestScore"];
    file.close();
}
void saveHighScore() {
    json data;
    data["highestScore"] = highscore;
    ofstream file("score.json");
    file << data.dump(4);
    file.close();
}
    
};
int main () {
    cout << "Starting the Game...\n" << endl;
    InitWindow(2*offset+cellsize * cellcount, 2*offset+cellsize * cellcount, "retro snake");
    SetTargetFPS(60);
    
    Game game;
    
    while(WindowShouldClose() == false) 
    {
        BeginDrawing();

        if(eventTriggered(0.25))
        {
            game.update();
        }

        if(IsKeyPressed(KEY_UP)&& game.snake.dirrection.y != 1)
        {
            game.snake.dirrection = Vector2{0, -1};
            game.running = true;
        }
        if(IsKeyPressed(KEY_DOWN)&& game.snake.dirrection.y != -1)
        {
            game.snake.dirrection = Vector2{0, 1};
            game.running = true;
        }
        if(IsKeyPressed(KEY_LEFT)&& game.snake.dirrection.x != 1)
        {
            game.snake.dirrection = Vector2{-1, 0};
            game.running = true;
        }
        if(IsKeyPressed(KEY_RIGHT)&& game.snake.dirrection.x != -1)
        {
            game.snake.dirrection = Vector2{1, 0};
            game.running = true;
        }   
        
        //drawing        
        ClearBackground(green);
        DrawRectangleLinesEx(Rectangle{(float)(offset-5), (float)(offset-5), (float)(cellsize * cellcount+10), (float)(cellsize * cellcount+10) }, 5, darkGreen);
        DrawText("Retro snake",offset-5, 20,40, darkGreen);
        DrawText(TextFormat("Current Score: %i", game.score), offset-50, offset + cellsize * cellcount + 10,  40, darkGreen);
        DrawText(TextFormat("Highest Score: %i", game.highscore), offset+450, offset + cellsize * cellcount + 10, 40, darkGreen);
        game.Draw();


        EndDrawing();
    }

    CloseWindow();
}