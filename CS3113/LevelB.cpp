#include "LevelB.h"

LevelB::LevelB()                                      : Scene { {0.0f}, nullptr   } {}
LevelB::LevelB(Vector2 origin, const char *bgHexCode) : Scene { origin, bgHexCode } {}

LevelB::~LevelB() { shutdown(); }

void LevelB::initialise()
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
      LEVELB_WIDTH, LEVELB_HEIGHT, // map grid cols & rows
      (unsigned int *) mLevelData, // grid data
      "assets/game/tileset.png",   // texture filepath
      TILE_DIMENSION,              // tile size
      4, 1,                        // texture cols & rows
      mOrigin                      // in-game origin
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
      {mOrigin.x - 300.0f, mOrigin.y - 200.0f}, // position
      {52.5f, 70.0f},                           // scale
      "assets/game/walk.png",                   // texture file address
      ATLAS,                                    // single image or atlas?
      { 4, 4 },                                 // atlas dimensions
      joseAnimationAtlas,                       // actual atlas
      PLAYER                                    // entity type
   );

   mGameState.jose->setJumpingPower(550.0f);
   mGameState.jose->setColliderDimensions({
      mGameState.jose->getScale().x * 0.8f,
      mGameState.jose->getScale().y * 0.9f
   });
   mGameState.jose->setAcceleration({0.0f, ACCELERATION_OF_GRAVITY});

   /*
      ----------- FOLLOWER AI -----------
   */
   mGameState.enemy = new Entity(
      {mOrigin.x + 100.0f, mOrigin.y - 00.0f}, // position
      {50.0f, 50.0f},                          // scale
      "assets/game/AI2.png",                   // texture
      AI                                       // entity type
   );
   mGameState.enemy->setAIType(FOLLOWER);
   mGameState.enemy->setAIState(IDLE);
   mGameState.enemy->setColliderDimensions({50.0f, 50.0f});
   mGameState.enemy->setSpeed(150);
   mGameState.enemy->setAcceleration({0.0f, ACCELERATION_OF_GRAVITY});

   /*
      ----------- HEART -----------
   */
   mGameState.heart = new Entity(
      {mOrigin.x + 350.0f, mOrigin.y - 300.0f},  // position
      {40.0f, 40.0f},                            // scale
      "assets/game/heart.png",                   // texture
      HEART                                      // entity type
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

void LevelB::update(float deltaTime)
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

void LevelB::render()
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

void LevelB::shutdown()
{
   delete mGameState.jose;
   delete mGameState.map;
   delete mGameState.enemy;
   delete mGameState.heart;

   UnloadMusicStream(mGameState.bgm);
   UnloadSound(mGameState.jumpSound);
}
