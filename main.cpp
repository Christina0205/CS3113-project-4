/**
* Author: Christina Jiang
* Assignment: Rise of the AI
* Date due: 2025-11-08, 11:59pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "CS3113/Menu.h"
#include "CS3113/LevelA.h"
#include "CS3113/LevelB.h"
#include "CS3113/LevelC.h"

// Global Constants
constexpr int SCREEN_WIDTH     = 1000,
              SCREEN_HEIGHT    = 600,
              FPS              = 120,
              NUMBER_OF_SCENES = 4; 

constexpr Vector2 ORIGIN      = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };
            
constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;

// Global Variables
AppStatus gAppStatus   = RUNNING;
float gPreviousTicks   = 0.0f,
      gTimeAccumulator = 0.0f;

Scene *gCurrentScene = nullptr;
std::vector<Scene*> gScenes = {};

// four scenes
Menu   *gMenu   = nullptr;
LevelA *gLevelA = nullptr;
LevelB *gLevelB = nullptr;
LevelC *gLevelC = nullptr;

// lives System
int gLives = 3;
bool gGameOver = false;
bool gGameWon = false;
Music gWinMusic;
Music gLoseMusic;
float gEndGameTimer = 0.0f;
constexpr float END_GAME_DISPLAY_TIME = 10.0f;

// Function Declarations
void switchToScene(Scene *scene);
void initialise();
void processInput();
void update();
void render();
void shutdown();

void switchToScene(Scene *scene)
{   
    gCurrentScene = scene;
    gCurrentScene->initialise();
}

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Rise of The AI");
    InitAudioDevice();

    gMenu   = new Menu(ORIGIN, "#000000ff");
    gLevelA = new LevelA(ORIGIN, "#e8745cff");
    gLevelB = new LevelB(ORIGIN, "#59aff6ff");
    gLevelC = new LevelC(ORIGIN, "#d777e4ff");

    gScenes.push_back(gLevelA);
    gScenes.push_back(gLevelB);
    gScenes.push_back(gLevelC);

    // load win/lose music
    gWinMusic = LoadMusicStream("assets/game/win_music.mp3");
    gLoseMusic = LoadMusicStream("assets/game/lose_music.mp3");
    SetMusicVolume(gWinMusic, 0.5f);
    SetMusicVolume(gLoseMusic, 0.5f);

    switchToScene(gMenu); // go back to menu scene

    SetTargetFPS(FPS);
}

void processInput() 
{
    if (gCurrentScene->getState().jose != nullptr)
    {
        gCurrentScene->getState().jose->resetMovement();

        if      (IsKeyDown(KEY_A)) gCurrentScene->getState().jose->moveLeft();
        else if (IsKeyDown(KEY_D)) gCurrentScene->getState().jose->moveRight();

        if (IsKeyPressed(KEY_W) && 
            gCurrentScene->getState().jose->isCollidingBottom())
        {
            gCurrentScene->getState().jose->jump();
            PlaySound(gCurrentScene->getState().jumpSound);
        }

        if (GetLength(gCurrentScene->getState().jose->getMovement()) > 1.0f) 
            gCurrentScene->getState().jose->normaliseMovement();
    }

    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) gAppStatus = TERMINATED;
}

void update() 
{
    float ticks = (float) GetTime();
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks  = ticks;

    deltaTime += gTimeAccumulator;

    if (deltaTime < FIXED_TIMESTEP)
    {
        gTimeAccumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP)
    {
        if (gGameOver || gGameWon){
            // music stream for win/lose music
            if (gGameWon) UpdateMusicStream(gWinMusic);
            else UpdateMusicStream(gLoseMusic);
            
            gEndGameTimer += FIXED_TIMESTEP;
            
            // return to menu and reset
            if (gEndGameTimer >= END_GAME_DISPLAY_TIME)
            {
                if (gGameWon) StopMusicStream(gWinMusic);
                else StopMusicStream(gLoseMusic);
                
                // reset gamestate
                gLives = 3;
                gGameOver = false;
                gGameWon = false;
                gEndGameTimer = 0.0f;
                
                // return to menu
                switchToScene(gMenu);
            }
        } else {
            gCurrentScene->update(FIXED_TIMESTEP);
            
            if (gCurrentScene != gMenu && gCurrentScene->getState().jose != nullptr) {
                Entity *player = gCurrentScene->getState().jose;
                Entity *enemy = gCurrentScene->getState().enemy;
                Entity *heart = gCurrentScene->getState().heart;
                
                // Check player and AI collision
                if (enemy != nullptr && enemy->isActive()) {
                    float xDist = fabs(player->getPosition().x - enemy->getPosition().x);
                    float yDist = fabs(player->getPosition().y - enemy->getPosition().y);
                    float xOverlap = (player->getColliderDimensions().x + enemy->getColliderDimensions().x) / 2.0f;
                    float yOverlap = (player->getColliderDimensions().y + enemy->getColliderDimensions().y) / 2.0f;
                    
                    if (xDist < xOverlap && yDist < yOverlap) {
                        gLives--;
                        if (gLives <= 0) {
                            gGameOver = true;
                            StopMusicStream(gCurrentScene->getState().bgm);
                            PlayMusicStream(gLoseMusic);
                        } else {
                            // Respawn by restarting current level
                            gCurrentScene->initialise();
                        }
                    }
                }
                
                // Check player-heart collision
                if (heart != nullptr && heart->isActive()) {
                    float xDist = fabs(player->getPosition().x - heart->getPosition().x);
                    float yDist = fabs(player->getPosition().y - heart->getPosition().y);
                    float xOverlap = (player->getColliderDimensions().x + heart->getColliderDimensions().x) / 2.0f;
                    float yOverlap = (player->getColliderDimensions().y + heart->getColliderDimensions().y) / 2.0f;
                    
                    if (xDist < xOverlap && yDist < yOverlap) {
                        heart->deactivate();
                        if (gCurrentScene == gLevelC) {
                            gGameWon = true;
                            StopMusicStream(gCurrentScene->getState().bgm);
                            PlayMusicStream(gWinMusic);
                        } else if (gCurrentScene == gLevelA) { switchToScene(gLevelB);
                        } else if (gCurrentScene == gLevelB) { switchToScene(gLevelC);
                        }
                    }
                }
                // Check for player death
                float playerY = player->getPosition().y;
                if (playerY > 800.0f){
                    gLives--;
                    if (gLives <= 0) {
                        gGameOver = true;
                        StopMusicStream(gCurrentScene->getState().bgm);
                        PlayMusicStream(gLoseMusic);
                    } else {
                        gCurrentScene->initialise();
                    }
                }
            }
        }
        deltaTime -= FIXED_TIMESTEP;
    }
}

void render()
{
    BeginDrawing();
    
    if (gCurrentScene == gMenu){
        gCurrentScene->render();
    } else{
        BeginMode2D(gCurrentScene->getState().camera);
        gCurrentScene->render();
        EndMode2D();
        
        // Display lives counter (outside camera transform, fixed to screen)
        if (!gGameOver && !gGameWon) {
            DrawText(TextFormat("Lives: %d", gLives), 20, 20, 30, WHITE);
        }
    }
    
    // win/lose messages
    int fontSize = 60;
    if (gGameOver) {
        const char* loseText = "You Lose";
        DrawText(loseText, SCREEN_WIDTH/2-100, SCREEN_HEIGHT/2 - fontSize/2, fontSize, RED);
    } else if (gGameWon) {
        const char* winText = "You Win";
        DrawText(winText, SCREEN_WIDTH/2-100, SCREEN_HEIGHT/2 - fontSize/2, fontSize, GREEN);
    }
    
    EndDrawing();
}

void shutdown() 
{
    delete gMenu;
    delete gLevelA;
    delete gLevelB;
    delete gLevelC;

    for (int i = 0; i < gScenes.size(); i++) gScenes[i] = nullptr;

    // Unload win/lose music
    UnloadMusicStream(gWinMusic);
    UnloadMusicStream(gLoseMusic);

    CloseAudioDevice();
    CloseWindow();
}

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();

        int nextID = gCurrentScene->getState().nextSceneID;
        if (nextID >= 0)
        {
            switchToScene(gScenes[nextID]);
        }

        render();
    }

    shutdown();

    return 0;
}
