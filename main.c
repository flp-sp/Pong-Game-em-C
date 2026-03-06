#include <raylib.h>

int w_width = 1080;
int w_height = 720;

int p_score = 0;
int b_score = 0;

float f_width = 1080.0;
float f_height = 720.0;

const int SPEED_BALL = 5;
const int SPEED_PAD = 4;
const int PADDING = 10; 

typedef struct Ball
{
  float x,y;
  int speed_x,speed_y;
  int radius;
}Ball;

typedef struct Paddle{
    float x, y;
    int speed_x, speed_y;
    int width, height;
}Paddle;

void DrawBall(Ball *ball)
{
  DrawCircle(ball->x,ball->y,ball->radius,WHITE);
}

void UpdateBall(Ball *ball, Paddle *player, Paddle *ai)
{
  ball->x += ball->speed_x;
  ball->y += ball->speed_y;

  if(ball->y == w_height - ball->radius || ball->y == ball->radius)
  {
    ball->speed_y *= -1;
  }
  if(ball->x <= player->x + player->width && (ball->y > player->y && ball->y < player->y + player->height))
  {
    ball->speed_x *= -1;
  }
  if(ball->x >= ai->x - ai->width && (ball->y > ai->y && ball->y < ai->y + ai->height))
  {
    ball->speed_x *= -1;
  }
  if(ball->x < -1)
  {
    b_score++;
    ball->x = f_width/2;
    ball->y = f_height/2;
  }
  if(ball->x > w_width + 1)
  {
    p_score++;
    ball->x = f_width/2;
    ball->y = f_height/2;
  }
}

void DrawPlayer(Paddle *player)
{
    DrawRectangle(player->x, player->y, player->width, player->height, WHITE);
}

void UpdatePlayer(Paddle *player)
{
    if(IsKeyDown(KEY_UP))
    {
        player->y -= player->speed_y;
    }
    if(IsKeyDown(KEY_DOWN))
    {
        player->y += player->speed_y;
    }

    if(player->y <= 0)
    {
        player->y = 0;
    }
    if(player->y + player->height >= f_height)
    {
        player->y = f_height - player->height;
    }
}

void DrawAI(Paddle *ai)
{
    DrawRectangle(ai->x, ai->y, ai->width, ai->height, WHITE);
}

void UpdateAI(Paddle *ai, Ball *ball)
{
    if(ai->y + 65 < ball->y)
    {
        ai->y += ai->speed_y; // desce
    }
    if(ai->y + 65 > ball->y)
    {
        ai->y -= ai->speed_y; // sobe
    }

    if(ai->y + ai->height > f_height)
    {
        ai->y -= ai->speed_y;
    }
    if(ai->y < 0)
    {
        ai->y += ai->speed_y;
    }
}

int main()
{
  InitWindow(w_width,w_height,"Pong Game");
  SetTargetFPS(60);

  Ball ball = {f_width/2.0,f_height/2.0,SPEED_BALL,SPEED_BALL,20};

  Paddle player = {PADDING,f_height/2 - 65,SPEED_PAD,SPEED_PAD,20,130};

  Paddle ai = {w_width - PADDING - 20,f_height/2,SPEED_PAD,SPEED_PAD,20,130};

  while(!WindowShouldClose())
  {
    //Update
    UpdateBall(&ball, &player, &ai);
    UpdatePlayer(&player);
    UpdateAI(&ai, &ball);

    //Draw
    BeginDrawing();
    ClearBackground(BLACK);
    
    DrawBall(&ball);
    DrawPlayer(&player);
    DrawAI(&ai);

    DrawLine(w_width/2, 0, w_width/2, w_height, WHITE);

    DrawText(TextFormat("Placar: %d x %d",p_score,b_score), 250, 80, 30, GREEN);   

    EndDrawing();
  }

  CloseWindow(); 

  return 0;
}