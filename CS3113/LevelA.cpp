#include "LevelA.h"

LevelA::LevelA()                                      : Scene { {0.0f}, nullptr   } {}
LevelA::LevelA(Vector2 origin, const char *bgHexCode) : Scene { origin, bgHexCode } {}

LevelA::~LevelA() { shutdown(); }

void LevelA::initialise()
{
   mGameState.nextSceneID = -1;

   mGameState.bgm = LoadMusicStream("assets/game/the_pixeltown_grand_prix_looping.ogg");
   SetMusicVolume(mGameState.bgm, 0.33f);
   PlayMusicStream(mGameState.bgm);
   mGameState.jumpSound = LoadSound("assets/game/jump.ogg");

   /*
      ----------- MAP -----------
   */
   mGameState.map = new Map(
      LEVEL_WIDTH, LEVEL_HEIGHT,  
      (unsigned int *) mLevelData,
      "assets/game/tileset.png",
      TILE_DIMENSION,              
      4, 1,                       
      mOrigin  
   );

   /*
      ----------- PROTAGONIST -----------
   */
   std::map<Direction, std::vector<int>> joseAnimationAtlas = {
      {DOWN,  { 0, 1, 2, 3 }},
      {RIGHT, { 4, 5, 6, 7 }},
      {LEFT,  { 8, 9, 10, 11 }},
      {UP,    { 12, 13, 14, 15 }},
   };

   float sizeRatio  = 48.0f / 64.0f;

   mGameState.jose = new Entity(
      {mOrigin.x - 300.0f, mOrigin.y - 200.0f}, 
      {52.5f, 70.0f}, 
      "assets/game/walk.png",
      ATLAS, 
      { 4, 4 }, 
      joseAnimationAtlas,  
      PLAYER    
   );

   mGameState.jose->setJumpingPower(550.0f);
   mGameState.jose->setColliderDimensions({
      mGameState.jose->getScale().x * 0.8f,
      mGameState.jose->getScale().y * 0.9f
   });
   mGameState.jose->setAcceleration({0.0f, ACCELERATION_OF_GRAVITY});

   /*
      ----------- WANDERER AI -----------
   */
   mGameState.enemy = new Entity(
      {mOrigin.x - 100.0f, mOrigin.y - 100.0f}, 
      {50.0f, 50.0f}, 
      "assets/game/AI1.png", 
      AI
   );
   mGameState.enemy->setAIType(WANDERER);
   mGameState.enemy->setAIState(WALKING);
   mGameState.enemy->setColliderDimensions({50.0f, 50.0f});
   mGameState.enemy->setSpeed(100);
   mGameState.enemy->setAcceleration({0.0f, ACCELERATION_OF_GRAVITY});

   /*
      ----------- HEART -----------
   */
   mGameState.heart = new Entity(
      {mOrigin.x + 350.0f, mOrigin.y - 100.0f}, 
      {40.0f, 40.0f},   
      "assets/game/heart.png",   
      HEART           
   );
   mGameState.heart->setColliderDimensions({40.0f, 40.0f});

   /*
      ----------- CAMERA -----------
   */
   mGameState.camera = { 0 };                                    // zero initialize
   mGameState.camera.target = mGameState.jose->getPosition();    // camera follows player
   mGameState.camera.offset = mOrigin;                           // camera offset to center of screen
   mGameState.camera.rotation = 0.0f;                            // no rotation
   mGameState.camera.zoom = 1.0f;                                // default zoom
}

void LevelA::update(float deltaTime)
{
   UpdateMusicStream(mGameState.bgm);

   mGameState.jose->update(
      deltaTime,      // delta time / fixed timestep
      nullptr,        // player
      mGameState.map, // map
      nullptr,        // collidable entities
      0               // col. entity count
   );

   // Update enemy
   mGameState.enemy->update(
      deltaTime,           // delta time
      mGameState.jose,     // player (target)
      mGameState.map,      // map
      nullptr,             // collidable entities
      0                    // col. entity count
   );

   // Update heart
   if (mGameState.heart->isActive())
   {
      mGameState.heart->update(deltaTime, nullptr, mGameState.map, nullptr, 0);
   }

   Vector2 currentPlayerPosition = { mGameState.jose->getPosition().x, mOrigin.y };

   panCamera(&mGameState.camera, &currentPlayerPosition);
}

void LevelA::render()
{
   ClearBackground(ColorFromHex(mBGColourHexCode));

   mGameState.map->render();
   mGameState.jose->render();
   mGameState.enemy->render();
   
   if (mGameState.heart->isActive())
   {
      mGameState.heart->render();
   }
}

void LevelA::shutdown()
{
   delete mGameState.jose;
   delete mGameState.map;
   delete mGameState.enemy;
   delete mGameState.heart;

   UnloadMusicStream(mGameState.bgm);
   UnloadSound(mGameState.jumpSound);
}
