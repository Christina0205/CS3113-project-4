#include "Menu.h"

Menu::Menu()                                      : Scene { {0.0f}, nullptr   } {}
Menu::Menu(Vector2 origin, const char *bgHexCode) : Scene { origin, bgHexCode } {}

Menu::~Menu() { shutdown(); }

void Menu::initialise()
{
    mGameState.nextSceneID = -1; 
    
    mMenuBackground = LoadTexture("assets/game/MenuScreen.png");
    
    // Initialize camera for menu
    mGameState.camera = { 0 };
    mGameState.camera.target = mOrigin;
    mGameState.camera.offset = mOrigin;
    mGameState.camera.rotation = 0.0f;
    mGameState.camera.zoom = 1.0f;
}

void Menu::update(float deltaTime)
{
    if (IsKeyPressed(KEY_ENTER))
    {
        mGameState.nextSceneID = 0; // change to LevelA
    }
}

void Menu::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));
    
    Rectangle sourceRect = { 0, 0, (float)mMenuBackground.width, (float)mMenuBackground.height };
    Rectangle destRect = { 0, 0, 1000, 600 }; 
    Vector2 origin = { 0, 0 };
    
    DrawTexturePro(mMenuBackground, sourceRect, destRect, origin, 0.0f, WHITE);
}

void Menu::shutdown()
{
    UnloadTexture(mMenuBackground);
}
