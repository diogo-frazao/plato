#include "level.h"

#include "core/input.h"
#include "components.h"
#include "debugUtils.h"
#include "imgui.h"
#include <SDL3/SDL_render.h>

int lightThatFollowsPlayerEntityId = k_invalidId;

static bool s_isInsideRestaurant = false;
static float s_multiPurpuseTimer = 0.f;
float k_restaurantBaseY = 60.f;

static int32_t s_darkenedRoomShadowEntityId = k_invalidId;
static int32_t s_bigRoomShadowEntityId = k_invalidId;
static int32_t s_bakedHighlightsEntityId = k_invalidId;

static int32_t s_pantryTableEntityId = k_invalidId;
static int32_t s_resturantChairEntityId = k_invalidId;

void createBlockAtPositionWithSize(Vec2 pos, IVec2 size)
{
    Entity& block = addEntity("colliderInvisibleBlock");
    addComponentToEntity<SpriteComponent>(block)->setupSpriteForLayer(TODO_TEMOVE_INVISIBLE_SPRITE, LEVEL_GEOMETRY_LAYER);
    getComponentFromEntity<TransformComponent>(block)->previousPosition = { (float)pos.x, (float)pos.y };
    getComponentFromEntity<TransformComponent>(block)->position = { (float)pos.x, (float)pos.y };
    addComponentToEntity<RectColliderComponent>(block)->collider = RectCollider({ 0, 0 }, { size.x, size.y });
    getComponentFromEntity<RectColliderComponent>(block)->isLevelGeometry = true;
}

void createBlockAtPosition(IVec2 position)
{
    Entity& block = addEntity("colliderInvisibleBlock");
    addComponentToEntity<SpriteComponent>(block)->setupSpriteForLayer(TODO_TEMOVE_INVISIBLE_SPRITE, LEVEL_GEOMETRY_LAYER);
    getComponentFromEntity<TransformComponent>(block)->previousPosition = { (float)position.x, (float)position.y };
    getComponentFromEntity<TransformComponent>(block)->position = { (float)position.x, (float)position.y };
    addComponentToEntity<RectColliderComponent>(block)->collider = RectCollider({ 0, 0 }, { 8, 8 });
    getComponentFromEntity<RectColliderComponent>(block)->isLevelGeometry = true;
}

void overrideColliderOffsetsBasedOnCurrentSprite()
{
    static const IVec2 k_emptyIVec = { 0,0 };

    for (Entity& entity : getAllEntities())
    {
        if (entity.id == k_invalidId)
        {
            continue;
        }

        if (!entityHasComponent<SpriteComponent>(entity) ||
            !(getComponentFromEntity<SpriteComponent>(entity)->collidertopLeftPointOffset.x > 0) ||
            !(getComponentFromEntity<SpriteComponent>(entity)->collidertopLeftPointOffset.y > 0) ||
            !entityHasComponent<RectColliderComponent>(entity))
        {
            continue;
        }

        getComponentFromEntity<RectColliderComponent>(entity)->collider.topLeftPointOffset = getComponentFromEntity<SpriteComponent>(entity)->collidertopLeftPointOffset;
    }
}

void createOrReplaceAndAssignBakedHighlightForEntity(Entity* entity)
{
    if (!entityHasComponent<SpriteComponent>(*entity))
    {
        D_LOG(WARNING, "Trying to create highlight for entity %s without sprite, returning", entity->debugName);
        return;
    }

    auto* t = getComponentFromEntity<TransformComponent>(*entity);
    auto* s = getComponentFromEntity<SpriteComponent>(*entity);

    IVec2 bakedHighlightOffsetOnAtlas = { s->atlasOffset.x + s->size.x + 3, s->atlasOffset.y };

    Entity& bakedHighlightEntity = s->bakedHighlightEntityId > k_invalidId ? getEntityById(s->bakedHighlightEntityId) : addEntity("bakedHighlight", t->position);
    auto* bakedHighlightS = entityHasComponent<SpriteComponent>(bakedHighlightEntity) ? getComponentFromEntity<SpriteComponent>(bakedHighlightEntity) : addComponentToEntity<SpriteComponent>(bakedHighlightEntity);
    bakedHighlightS->setupManualSpriteForLayer(bakedHighlightOffsetOnAtlas, s->size, GAME_ATLAS, BAKED_HIGHLIGHTS_LAYER);
    s->bakedHighlightEntityId = bakedHighlightEntity.id;

    // Adjust baked highlight alpha do match the rest of the baked highlights
    Entity& b = getEntityById(s_bakedHighlightsEntityId);
    bakedHighlightS->color.a = getComponentFromEntity<SpriteComponent>(b)->color.a;
}

void setupOutsideRestaurantScene()
{
    s_isInsideRestaurant = false;

    Entity& bg = addEntity("bg");
    addComponentToEntity<SpriteComponent>(bg)->setupSpriteForLayer(TODO_REMOVE_BG_SPRITE, BEHIND_LIGHTS_LAYER);

    Entity& geometry = addEntity("geometry", { 0, 135 });
    addComponentToEntity<SpriteComponent>(geometry)->setupSpriteForLayer(TODO_REMOVE_LEVEL_GEOMETRY_SPRITE, LEVEL_GEOMETRY_LAYER);

    Entity& fg = addEntity("fg", { 34, 129 });
    addComponentToEntity<SpriteComponent>(fg)->setupSpriteForLayer(TODO_REMOVE_FG_SPRITE, BAKED_HIGHLIGHTS_LAYER);

    Entity& darwinLettersLight = addEntity("darwinLettersLight");
    addComponentToEntity<SpriteComponent>(darwinLettersLight)->setupSpriteForLayer(ROUND_LIGHT_SPRITE, FRONT_LIGHTS_LAYER);
    getComponentFromEntity<TransformComponent>(darwinLettersLight)->position = { 220, 55 };
    getComponentFromEntity<TransformComponent>(darwinLettersLight)->scale = { 1.5f, 0.4f };
    getComponentFromEntity<SpriteComponent>(darwinLettersLight)->color = { 200, 0, 0 , 255 };

    Entity& darwinLettersSmallGlow = addEntity("darwinLettersSmallGlow");
    addComponentToEntity<SpriteComponent>(darwinLettersSmallGlow)->setupSpriteForLayer(ROUND_LIGHT_SPRITE, FRONT_LIGHTS_LAYER);
    getComponentFromEntity<TransformComponent>(darwinLettersSmallGlow)->position = { 225, 20 };
    getComponentFromEntity<TransformComponent>(darwinLettersSmallGlow)->scale = { 1.35f, 2.f };
    getComponentFromEntity<SpriteComponent>(darwinLettersSmallGlow)->color = { 80, 0, 0 , 255 };

    Entity& streetLampLight = addEntity("streetLampLight");
    addComponentToEntity<SpriteComponent>(streetLampLight)->setupSpriteForLayer(STREET_LAMP_LIGHT_SPRITE, FRONT_LIGHTS_LAYER);
    getComponentFromEntity<TransformComponent>(streetLampLight)->position = { 24, 86 };
    getComponentFromEntity<TransformComponent>(streetLampLight)->scale = { 1.f, 1.f };
    getComponentFromEntity<SpriteComponent>(streetLampLight)->color = { 43, 15, 0 , 255 };

    Entity& streetLampGlow = addEntity("streetLampGlow");
    addComponentToEntity<SpriteComponent>(streetLampGlow)->setupSpriteForLayer(ROUND_LIGHT_SPRITE, FRONT_LIGHTS_LAYER);
    getComponentFromEntity<TransformComponent>(streetLampGlow)->position = { 36, 88 };
    getComponentFromEntity<TransformComponent>(streetLampGlow)->scale = { 0.2f, 0.2f };
    getComponentFromEntity<SpriteComponent>(streetLampGlow)->color = { 125, 50, 0 , 200 };

    Entity& lightThatFollowsPlayer = addEntity("lightThatFollowsPlayer");
    addComponentToEntity<SpriteComponent>(lightThatFollowsPlayer)->setupSpriteForLayer(BIG_ROUND_LIGHT_SPRITE, BACK_LIGHTS_LAYER);
    getComponentFromEntity<TransformComponent>(lightThatFollowsPlayer)->position = { 36, 88 };
    getComponentFromEntity<TransformComponent>(lightThatFollowsPlayer)->scale = { 0.5f, 0.5f };
    getComponentFromEntity<SpriteComponent>(lightThatFollowsPlayer)->color = { 87, 69, 50, 42 };
    lightThatFollowsPlayerEntityId = lightThatFollowsPlayer.id;

    Entity& dummyEnemy = addEntity("dummyEnemy", { 160, 0 });
    addComponentToEntity<SpriteComponent>(dummyEnemy)->setupAnimationForLayer(OSKAR_IDLE_SPRITE, BAKED_HIGHLIGHTS_LAYER, true, 70, 900);
    addComponentToEntity<RectColliderComponent>(dummyEnemy)->collider = RectCollider({ 4, 4 }, { 9, 17 });
    getComponentFromEntity<SpriteComponent>(dummyEnemy)->flipX = true;
    auto* enemyMovementComponent = addComponentToEntity<MovementComponent>(dummyEnemy);
    addComponentToEntity<AttackingComponent>(dummyEnemy);
    getComponentFromEntity<TransformComponent>(dummyEnemy)->useDynamicScale = true;

#pragma region Level Gemoetry
    createBlockAtPosition({ 0, 152 });
    createBlockAtPosition({ 8, 152 });
    createBlockAtPosition({ 16, 152 });
    createBlockAtPosition({ 24, 152 });
    createBlockAtPosition({ 32, 152 });
    createBlockAtPosition({ 40, 152 });
    createBlockAtPosition({ 48, 152 });
    createBlockAtPosition({ 56, 152 });
    createBlockAtPosition({ 64, 152 });
    createBlockAtPosition({ 72, 152 });
    createBlockAtPosition({ 80, 152 });
    createBlockAtPosition({ 80, 144 });
    createBlockAtPosition({ 80, 136 });
    createBlockAtPosition({ 88, 136 });
    createBlockAtPosition({ 96, 136 });
    createBlockAtPosition({ 104, 136 });
    createBlockAtPosition({ 104, 144 });
    createBlockAtPosition({ 104, 152 });
    createBlockAtPosition({ 112, 152 });
    createBlockAtPosition({ 120, 152 });
    createBlockAtPosition({ 128, 152 });
    createBlockAtPosition({ 136, 152 });
    createBlockAtPosition({ 144, 152 });
    createBlockAtPosition({ 152, 152 });
    createBlockAtPosition({ 160, 152 });
    createBlockAtPosition({ 160, 144 });
    createBlockAtPosition({ 168, 144 });
    createBlockAtPosition({ 184, 144 });
    createBlockAtPosition({ 176, 144 });
    createBlockAtPosition({ 192, 144 });
    createBlockAtPosition({ 200, 144 });
    createBlockAtPosition({ 216, 144 });
    createBlockAtPosition({ 208, 144 });
    createBlockAtPosition({ 224, 144 });
    createBlockAtPosition({ 232, 144 });
    createBlockAtPosition({ 240, 144 });
    createBlockAtPosition({ 248, 144 });
    createBlockAtPosition({ 256, 144 });
    createBlockAtPosition({ 264, 144 });
    createBlockAtPosition({ 272, 144 });
    createBlockAtPosition({ 280, 144 });
    createBlockAtPosition({ 288, 144 });
    createBlockAtPosition({ 296, 144 });
    createBlockAtPosition({ 304, 144 });
    createBlockAtPosition({ 312, 144 });
    createBlockAtPosition({ 320, 144 });
#pragma endregion
}

void setupInsideRestaurantScene()
{
    s_isInsideRestaurant = true;

    {
        Entity& bgColor = addEntity("bgColor");
        TransformComponent* t = getComponentFromEntity<TransformComponent>(bgColor);
        SpriteComponent* s = addComponentToEntity<SpriteComponent>(bgColor);
        s->setupSpriteForLayer(WHITE_ONE_BY_ONE_SPRITE, BEHIND_LIGHTS_LAYER);
        s->color = { 0, 0, 0, 255 };
        s->drawnAtScreenSpace = true;
        t->scale = { 322.f, 182.f };
        t->position = { 159, 179 };
    }

    {
        Entity& restaurant = addEntity("restaurant", { 14, k_restaurantBaseY });
        addComponentToEntity<SpriteComponent>(restaurant)->setupSpriteForLayer(TODO_REMOVE_RESTAURANT_INTERIOR, BEHIND_LIGHTS_LAYER);
        createBlockAtPositionWithSize({ 20, k_restaurantBaseY + 75.f }, { 1000, 18 });
    }

    {
        Entity& lightTopLeftB = addEntity("lightTopLeftB");
        auto* t = getComponentFromEntity<TransformComponent>(lightTopLeftB);
        t->position = { 276.f, 78.00f };
        t->scale = { 1.37f, 0.70f };
        addComponentToEntity<SpriteComponent>(lightTopLeftB);
        auto* s = getComponentFromEntity<SpriteComponent>(lightTopLeftB);
        s->color = { 255, 184, 107, 15 };
        s->setupSpriteForLayer(BIG_ROUND_LIGHT_SPRITE, FRONT_LIGHTS_LAYER);
    }

    {
        Entity& lightTopLeftM = addEntity("lightTopLeftM");
        auto* t = getComponentFromEntity<TransformComponent>(lightTopLeftM);
        t->position = { 295.f, 78.35f };
        t->scale = { 1.f, 0.70f };
        addComponentToEntity<SpriteComponent>(lightTopLeftM);
        auto* s = getComponentFromEntity<SpriteComponent>(lightTopLeftM);
        s->color = { 255, 133, 0, 12 };
        s->setupSpriteForLayer(BIG_ROUND_LIGHT_SPRITE, FRONT_LIGHTS_LAYER);
    }

    {
        Entity& lightTopLeftS = addEntity("lightTopLeftS");
        auto* t = getComponentFromEntity<TransformComponent>(lightTopLeftS);
        t->position = { 323.f, 65.91f };
        t->scale = { 0.55f, 0.80f };
        addComponentToEntity<SpriteComponent>(lightTopLeftS);
        auto* s = getComponentFromEntity<SpriteComponent>(lightTopLeftS);
        s->color = { 255, 173, 84, 10 };
        s->setupSpriteForLayer(BIG_ROUND_LIGHT_SPRITE, FRONT_LIGHTS_LAYER);
    }

    {
        Entity& brokenLight = addEntity("brokenLight");
        TransformComponent* t = getComponentFromEntity<TransformComponent>(brokenLight);
        SpriteComponent* s = addComponentToEntity<SpriteComponent>(brokenLight);
        s->setupSpriteForLayer(ROUND_LOW_QUALITY_LIGHT_SPRITE, FRONT_LIGHTS_LAYER);
        s->color = { 0, 240, 255, 37 };
        t->scale = { 1.f, 1.f };
        t->position = { 535.f, 45.f };
    }

    {
        Entity& lightTopRightB = addEntity("lightTopRightB");
        auto* t = getComponentFromEntity<TransformComponent>(lightTopRightB);
        t->position = { 596.f, 78.00f };
        t->scale = { 1.37f, 0.70f };
        addComponentToEntity<SpriteComponent>(lightTopRightB);
        auto* s = getComponentFromEntity<SpriteComponent>(lightTopRightB);
        s->color = { 255, 184, 107, 15 };
        s->setupSpriteForLayer(BIG_ROUND_LIGHT_SPRITE, FRONT_LIGHTS_LAYER);
    }

    {
        Entity& lightTopRightM = addEntity("lightTopRightM");
        auto* t = getComponentFromEntity<TransformComponent>(lightTopRightM);
        t->position = { 631.f, 75.19f };
        t->scale = { 0.80f, 0.70f };
        addComponentToEntity<SpriteComponent>(lightTopRightM);
        auto* s = getComponentFromEntity<SpriteComponent>(lightTopRightM);
        s->color = { 255, 133, 0, 12 };
        s->setupSpriteForLayer(BIG_ROUND_LIGHT_SPRITE, FRONT_LIGHTS_LAYER);
    }

    {
        Entity& lightTopRightS = addEntity("lightTopRightS");
        auto* t = getComponentFromEntity<TransformComponent>(lightTopRightS);
        t->position = { 651.f, 65.91f };
        t->scale = { 0.55f, 0.80f };
        addComponentToEntity<SpriteComponent>(lightTopRightS);
        auto* s = getComponentFromEntity<SpriteComponent>(lightTopRightS);
        s->color = { 255, 173, 84, 10 };
        s->setupSpriteForLayer(BIG_ROUND_LIGHT_SPRITE, FRONT_LIGHTS_LAYER);
    }

    {
        Entity& lightHighlightLeft = addEntity("lightHighlightLeft");
        auto* t = getComponentFromEntity<TransformComponent>(lightHighlightLeft);
        t->position = { 329.f, 78.f };
        addComponentToEntity<SpriteComponent>(lightHighlightLeft);
        auto* s = getComponentFromEntity<SpriteComponent>(lightHighlightLeft);
        s->color = { 255, 211, 131, 148 };
        s->setupSpriteForLayer(LONG_THIN_LIGHT_SPRITE, FRONT_LIGHTS_LAYER);
    }

    {
        Entity& lightHighlightRight = addEntity("lightHighlightRight");
        auto* t = getComponentFromEntity<TransformComponent>(lightHighlightRight);
        t->position = { 653.f, 77.f };
        auto* s = addComponentToEntity<SpriteComponent>(lightHighlightRight);
        s->color = { 255, 211, 131, 148 };
        s->setupSpriteForLayer(LONG_THIN_LIGHT_SPRITE, FRONT_LIGHTS_LAYER);
    }

    {
        Entity& bakedHighlights = addEntity("bakedHighlights");
        s_bakedHighlightsEntityId = bakedHighlights.id;
        addComponentToEntity<SpriteComponent>(bakedHighlights);
        auto* t = getComponentFromEntity<TransformComponent>(bakedHighlights);
        t->position = { 35.00f, 65.00f };
        t->scale = { 1.00f, 1.00f };
        auto* s = getComponentFromEntity<SpriteComponent>(bakedHighlights);
        s->color = { 255, 255, 255, 210 };
        s->setupSpriteForLayer(RESTAURANT_BAKED_HIGHLIGHTS_SPRITE, BAKED_HIGHLIGHTS_LAYER);
    }

    {
        Entity& floor = addEntity("floor");
        TransformComponent* t = getComponentFromEntity<TransformComponent>(floor);
        SpriteComponent* s = addComponentToEntity<SpriteComponent>(floor);
        s->setupSpriteForLayer(TODO_REMOVE_RESTAURANT_FLOOR_SPRITE, LEVEL_GEOMETRY_LAYER);
        t->position = { 24, k_restaurantBaseY + 75.f };
    }

    {
        Entity& darwin = addEntity("darwin", { 555.f, 110.f }, DARWIN_ENTITY);

        // Darwin starts at behind lights layer to be behind the table (which is on the same layer but in front since the entity is created later).
        // After, he is manually changed to CHARACTERS_LAYER
        addComponentToEntity<SpriteComponent>(darwin)->setupSpriteForLayer(DARWIN_PLACEHOLDER_SPRITE, BEHIND_LIGHTS_LAYER);
        getComponentFromEntity<SpriteComponent>(darwin)->flipX = false;

        addComponentToEntity<RectColliderComponent>(darwin)->collider = RectCollider({ 0,0 }, { 13, 18 });

        // Darwin starts without movement component since he's "floating" behind the table and not touching the floor

        s_darwinEntityId = darwin.id;
    }

    // Table fg to be in front of darwin
    {
        Entity& table = addEntity("restaurantTable", { 519.f, 115.f });
        addComponentToEntity<SpriteComponent>(table)->setupSpriteForLayer(RESTAURANT_TABLE_FG_SPRITE, BEHIND_LIGHTS_LAYER);
    }

    {
        Entity& pantryTable = addEntity("pantryTable", { 111.f, 130.f });
        addComponentToEntity<SpriteComponent>(pantryTable)->setupSpriteForLayer(PANTRY_TABLE_SPRITE, BEHIND_LIGHTS_LAYER);
        createOrReplaceAndAssignBakedHighlightForEntity(&pantryTable);
        s_pantryTableEntityId = pantryTable.id;
    }

    {
        Entity& restaurantChair = addEntity("restaurantChair", { 289.f, 121.f });
        addComponentToEntity<SpriteComponent>(restaurantChair)->setupSpriteForLayer(RESTAURANT_CHAIR_SPRITE, BEHIND_LIGHTS_LAYER);
        createOrReplaceAndAssignBakedHighlightForEntity(&restaurantChair);
        s_resturantChairEntityId = restaurantChair.id;
    }

    {
        Entity& hugo = addEntity("hugo", { 652.f, 106.f }, HUGO_ENTITY);
        addComponentToEntity<SpriteComponent>(hugo)->setupAnimationForLayer(HUGO_IDLE_SPRITE, CHARACTERS_LAYER, true, 70, 900);
        getComponentFromEntity<SpriteComponent>(hugo)->flipX = true;

        addComponentToEntity<RectColliderComponent>(hugo)->collider = RectCollider({ 4, 4 }, { 10, 21 });
        // We can't attack hugo until oskar dies
        auto* hugoA = addComponentToEntity<AttackingComponent>(hugo);
        hugoA->canBeAttacked = false;
        hugoA->weaponInHand = BOTTLE_THROWABLE_TYPE;
        hugoA->numberOfHitsToDie = 1;
        hugoA->shouldWaitToDie = true;

        auto* hugoM = addComponentToEntity<MovementComponent>(hugo);
        hugoM->maxHorizontalSpeed = 1.f;
        s_hugoEntityId = hugo.id;

        getComponentFromEntity<TransformComponent>(hugo)->useDynamicScale = true;
    }

    {
        Entity& oskar = addEntity("oskar", { 559.f, 95.f }, OSKAR_ENTITY);
        addComponentToEntity<SpriteComponent>(oskar)->setupAnimationForLayer(OSKAR_IDLE_SPRITE, CHARACTERS_LAYER, true, 70, 900);
        getComponentFromEntity<SpriteComponent>(oskar)->flipX = true;

        addComponentToEntity<RectColliderComponent>(oskar)->collider = RectCollider({ 4, 4 }, { 9, 17 });
        addComponentToEntity<AttackingComponent>(oskar);
        getComponentFromEntity<TransformComponent>(oskar)->useDynamicScale = true;
        auto* oskarM = addComponentToEntity<MovementComponent>(oskar);
        oskarM->maxHorizontalSpeed = 1.f;
        s_oskarEntityId = oskar.id;
    }

    // Darkened room shadow
    {
        Entity& darkenedRoomShadow = addEntity("darkenedRoomShadow");
        auto* t = getComponentFromEntity<TransformComponent>(darkenedRoomShadow);
        t->position = { 166.f, 43.f };
        t->scale = { 1.00f, 1.00f };
        auto* s = addComponentToEntity<SpriteComponent>(darkenedRoomShadow);
        s->color = { 255, 255, 255, 255 };
        s->setupSpriteForLayer(DAKEN_ROOMS_SHADOW_SPRITE, DARKEN_ROOMS_LAYER);
        s->flipX = false;
        s_darkenedRoomShadowEntityId = darkenedRoomShadow.id;
    }

    // Big room shadow
    {
        Entity& bigRoomShadow = addEntity("bigRoomShadow");
        auto* t = getComponentFromEntity<TransformComponent>(bigRoomShadow);
        t->position = { 337.f, 147.f };
        t->scale = { 200.00f, 200.00f };
        auto* s = addComponentToEntity<SpriteComponent>(bigRoomShadow);
        s->color = { 0, 0, 0, 255 };
        s->setupSpriteForLayer(WHITE_ONE_BY_ONE_SPRITE, DARKEN_ROOMS_LAYER);
        s->flipX = false;
        s_bigRoomShadowEntityId = bigRoomShadow.id;
    }
}   

void createDummyEntities(int amount)
{
    for (int i = 0; i < amount; ++i)
    {
        Entity& entity = addEntity("dummyEntity");
        if (i == 0)
        {
            D_LOG(MINI, "Dummy Entities start at %i", entity.id);
        }
        if (i == amount - 1)
        {
            D_LOG(MINI, "Dummy Entities end at %i", entity.id);
        }
    }
}

void Level::start()
{
	s_renderingSystem.createLightsBuffers();
    s_renderingSystem.createInFrontOfEverythingBuffer();
    s_uiSystem.start();

    Entity& player = addEntity("player", { 67.f, k_restaurantBaseY + 48.f }, ROSTOV_ENTITY);
    SpriteComponent* playerSprite = addComponentToEntity<SpriteComponent>(player);
    auto* movementComponent = addComponentToEntity<MovementComponent>(player);
    addComponentToEntity<AttackingComponent>(player);
    getComponentFromEntity<TransformComponent>(player)->useDynamicScale = true;
    player.entityState = ON_CUTSCENE_STATE;

    Entity& crosshair = addEntity("crosshair");
    auto* crosshairSprite = addComponentToEntity<SpriteComponent>(crosshair);
    crosshairSprite->setupSpriteForLayer(CROSSHAIR_MELEE_WEAPON_SPRITE, CROSSHAIR_LAYER);
    crosshairSprite->drawnAtScreenSpace = true;

    Entity& cellphone = addEntity("cellphone", {10, 200});
    auto* cellphoneSprite = addComponentToEntity<SpriteComponent>(cellphone);
    cellphoneSprite->setupSpriteForLayer(CELLPHONE_IDLE_SPRITE, UI_LAYER);
    cellphoneSprite->drawnAtScreenSpace = true;

    Entity& playerEffects = addEntity("playerEffects");
    addComponentToEntity<SpriteComponent>(playerEffects)->setLayer(UI_LAYER);

    // We don't need to set the sprite since the player's sprite is handled on the movement system
    playerSprite->setLayer(CHARACTERS_LAYER);
    addComponentToEntity<RectColliderComponent>(player)->collider = RectCollider({ 4, 4 }, { 9, 17 });

    // Outside restaurant
    //setupOutsideRestaurantScene();

    // Inside restaurant
    setupInsideRestaurantScene();
    if (s_isInsideRestaurant)
    {
        s_renderingSystem.setTargetAmbientColor(64, 64, 64);
        s_camera.position = { 160.f, 90.f };
    }

    //_currentLevelStage = FREE_STAGE;
    //getComponentFromEntity<AttackingComponent>(player)->weaponInHand = ROSTOV_WEAPON_PISTOL_TYPE;
    //player.entityState = IDLE_STATE;
}

// TODO: Try as much as possible to remove this, we shouldn't set m->isMovingOnFloor. This is ignoring physics which is dumb.
bool moveEntityUntilXPosition(TransformComponent* t, MovementComponent* m, SpriteComponent* s, float targetXPosition)
{
    bool shouldMoveLeft = targetXPosition < t->position.x;

    if (abs(t->position.x - targetXPosition) < 1.f)
    {
        m->isAutoMoving = false;
        return true;
    }
    
    m->currentSpeed.x = shouldMoveLeft ? m->maxHorizontalSpeed * -1.f : m->maxHorizontalSpeed;
    s->flipX = shouldMoveLeft;
    m->isAutoMoving = true;
    return false;
}

void entityLookAtAnother(Entity* source, Entity* target)
{
    float sourceXPos = getComponentFromEntity<TransformComponent>(*source)->position.x;
    float targetXPos = getComponentFromEntity<TransformComponent>(*target)->position.x;

    SpriteComponent* sourceS = getComponentFromEntity<SpriteComponent>(*source);

    bool shouldLookRight = (targetXPos > sourceXPos) && sourceS->flipX;
    bool shouldLookLeft = (sourceXPos > targetXPos) && !sourceS->flipX;
    bool shouldLookAtSprite = shouldLookRight || shouldLookLeft;

    if (!shouldLookAtSprite)
    {
        return;
    }

    sourceS->flipX = !sourceS->flipX;
}

void finishHugoConversation(UISystem& u, Entity& player, Entity& hugo, bool& canHugoProvokeDarwin)
{
    u.popTensionBar();
    player.entityState = IDLE_STATE;
    getComponentFromEntity<AttackingComponent>(hugo)->canBeAttacked = true;
    canHugoProvokeDarwin = true;
}

void handleCameraShake(Camera& camera)
{
    if (camera.cameraShakeToPerform == NO_SHAKE)
    {
        return;
    }

    if (isTimerOngoing(camera.delayToShakeTimer))
    {
        camera.delayToShakeTimer += k_deltaTime;
        if (camera.delayToShakeTimer >= camera.delayToShake)
        {
            camera.delayToShake = 0.f;
            invalidateTimer(camera.delayToShakeTimer);
        }

        return;
    }

    switch (camera.cameraShakeToPerform)
    {
    case NO_SHAKE:
        break;
    case LIGHT_SHAKE:
        camera.targetPosition.x += 5.f;
        camera.targetPosition.y += 10.f;
        break;
    case LIGHT_MEDIUM_SHAKE:
        camera.targetPosition.x += 10.f;
        camera.targetPosition.y += 20.f;
        break;
    case MEDIUM_SHAKE:
        camera.targetPosition.x += 20.f;
        camera.targetPosition.y += 40.f;
        break;
    case STRONG_SHAKE:
        camera.targetPosition.x += 80.f;
        camera.targetPosition.y += 160.f;
        break;
    case MEGA_SHAKE:
        camera.targetPosition.x += 250.f;
        camera.targetPosition.y += 1000.f;
        break;
    }
    camera.cameraShakeToPerform = NO_SHAKE;
}

void Level::update()
{
    Entity& player = getEntityById(k_playerEntityId);
    TransformComponent* playerTransform = getComponentFromEntity<TransformComponent>(player);
    auto* playerM = getComponentFromEntity<MovementComponent>(player);
    auto* playerS = getComponentFromEntity<SpriteComponent>(player);
    auto* playerA = getComponentFromEntity<AttackingComponent>(player);
    auto* playerC = getComponentFromEntity<RectColliderComponent>(player);

    // Light that follows player
    if(lightThatFollowsPlayerEntityId != k_invalidId)
    {
        Entity& lightThatFollowsPlayer = getEntityById(lightThatFollowsPlayerEntityId);

        auto* playerSprite = getComponentFromEntity<SpriteComponent>(player);
        SpriteComponent* lightSprite = getComponentFromEntity<SpriteComponent>(lightThatFollowsPlayer);
        auto* lightTransform = getComponentFromEntity<TransformComponent>(lightThatFollowsPlayer);
  
        Vec2 targetPos = { playerTransform->position.x - 5,
                           playerTransform->position.y - 15 };
        getComponentFromEntity<TransformComponent>(lightThatFollowsPlayer)->position = targetPos;
    }

    // Update save position system
    {
        s_savePositionSystem.update();
    }

    UISystem& u = s_uiSystem;

    // Level logic
    switch (_currentLevelStage)
    {
        case MARKETING_PHONE_STAGE:
        {
            // Receive phone call
            if (isTimerOngoing(s_multiPurpuseTimer))
            {
                s_multiPurpuseTimer += k_deltaTime;

                float k_timeToShowCellphoneFirstTime = 1.f;
                if (s_multiPurpuseTimer >= k_timeToShowCellphoneFirstTime)
                {
                    s_uiSystem.receivePhoneCallAndPushDialogueOnAnswer(UISystem::DIALOGUE_UNKNOWN_FACE_SPRITE, MARKETING_PHONE_1);
                    invalidateTimer(s_multiPurpuseTimer);
                }
            }

            if (s_uiSystem.hasDialogueFinihsed(MARKETING_PHONE_1))
            {
                s_uiSystem.pushCellphoneDialogue(MARKETING_PHONE_2, { MARKETING_PHONE_2_A, MARKETING_PHONE_2_B});
            }

            if (s_uiSystem.hasChosenOption(MARKETING_PHONE_2_A))
            {
                s_uiSystem.pushCellphoneDialogue(MARKETING_PHONE_2_A_1);
            }
            else if (s_uiSystem.hasChosenOption(MARKETING_PHONE_2_B))
            {
                s_uiSystem.pushCellphoneDialogue(MARKETING_PHONE_2_B_1);
            }

            if (s_uiSystem.hasDialogueFinihsed(MARKETING_PHONE_2_B_1))
            {
                s_uiSystem.pushCellphoneDialogue(MARKETING_PHONE_2_B_2);
            }

            if (s_uiSystem.hasDialogueFinihsed(MARKETING_PHONE_2_A_1) || s_uiSystem.hasDialogueFinihsed(MARKETING_PHONE_2_B_2))
            {
                s_uiSystem.pushCellphoneDialogue(MARKETING_PHONE_3, { MARKETING_PHONE_3_A, MARKETING_PHONE_3_B, MARKETING_PHONE_3_C});
            }

            if (s_uiSystem.hasChosenOption(MARKETING_PHONE_3_A))
            {
                s_uiSystem.pushCellphoneDialogue(MARKETING_PHONE_3_A_1);
            }
            else if (s_uiSystem.hasChosenOption(MARKETING_PHONE_3_B))
            {
                s_uiSystem.pushCellphoneDialogue(MARKETING_PHONE_3_B_1);
            }
            else if (s_uiSystem.hasChosenOption(MARKETING_PHONE_3_C))
            {
                s_uiSystem.pushCellphoneDialogue(MARKETING_PHONE_3_C_1);
            }

            if (s_uiSystem.hasDialogueFinihsed(MARKETING_PHONE_3_B_1))
            {
                s_uiSystem.pushCellphoneDialogue(MARKETING_PHONE_3_B_2);
            }

            if (s_uiSystem.hasDialogueFinihsed(MARKETING_PHONE_3_A_1) || s_uiSystem.hasDialogueFinihsed(MARKETING_PHONE_3_B_2))
            {
                s_uiSystem.pushCellphoneDialogue(MARKETING_PHONE_4);
            }

            if (s_uiSystem.hasDialogueFinihsed(MARKETING_PHONE_3_C_1))
            {
                s_uiSystem.pushCellphoneDialogue(MARKETING_PHONE_3_C_2);
            }

            if (s_uiSystem.hasDialogueFinihsed(MARKETING_PHONE_3_C_2))
            {
                s_uiSystem.pushCellphoneDialogue(MARKETING_PHONE_3_C_3, { MARKETING_PHONE_3_C_3_I });
            }

            if (s_uiSystem.hasInterruptedMidSentence(MARKETING_PHONE_3_C_3_I) || s_uiSystem.hasDialogueFinihsed(MARKETING_PHONE_3_C_3))
            {
                s_uiSystem.pushCellphoneDialogue(MARKETING_PHONE_3_C_4, { MARKETING_PHONE_3_C_4_I });
            }

            if (s_uiSystem.hasDialogueFinihsed(MARKETING_PHONE_3_C_4))
            {
                s_uiSystem.pushCellphoneDialogue(MARKETING_PHONE_3_C_5, { MARKETING_PHONE_3_C_5_A, MARKETING_PHONE_3_C_5_B });
            }

            if (s_uiSystem.hasDialogueFinihsed(MARKETING_PHONE_4))
            {
                s_uiSystem.pushCellphoneDialogue(MARKETING_PHONE_5);
            }

            if (s_uiSystem.hasDialogueFinihsed(MARKETING_PHONE_5))
            {
                s_uiSystem.pushCellphoneDialogue(MARKETING_PHONE_6, { MARKETING_PHONE_6_I});
            }

            if (s_uiSystem.hasInterruptedMidSentence(MARKETING_PHONE_6_I))
            {
                s_uiSystem.pushCellphoneDialogue(MARKETING_PHONE_6_I_1);
            }

            if (s_uiSystem.hasDialogueFinihsed(MARKETING_PHONE_6) || s_uiSystem.hasDialogueFinihsed(MARKETING_PHONE_6_I_1))
            {
                s_uiSystem.pushCellphoneDialogue(MARKETING_PHONE_7, { MARKETING_PHONE_7_A, MARKETING_PHONE_7_B, MARKETING_PHONE_7_C });
            }

            if (s_uiSystem.hasChosenOption(MARKETING_PHONE_7_A))
            {
                s_uiSystem.pushCellphoneDialogue(MARKETING_PHONE_7_A_1);
            }
            else if (s_uiSystem.hasChosenOption(MARKETING_PHONE_7_B))
            {
                s_uiSystem.pushCellphoneDialogue(MARKETING_PHONE_8, { MARKETING_PHONE_8_I });
            }

            if (s_uiSystem.hasDialogueFinihsed(MARKETING_PHONE_7_A_1))
            {
                s_uiSystem.pushCellphoneDialogue(MARKETING_PHONE_8, { MARKETING_PHONE_8_I });
            }

            if (s_uiSystem.hasInterruptedMidSentence(MARKETING_PHONE_8_I) || s_uiSystem.hasDialogueFinihsed(MARKETING_PHONE_8))
            {
                s_uiSystem.pushCellphoneDialogue(MARKETING_PHONE_9, { MARKETING_PHONE_9_I });
            }

            if (s_uiSystem.hasDialogueFinihsed(MARKETING_PHONE_9))
            {
                s_uiSystem.pushCellphoneDialogue(MARKETING_PHONE_10, { MARKETING_PHONE_10_A, MARKETING_PHONE_10_B });
            }

            // Fatal choices that hang up the phone
            if (s_uiSystem.hasChosenOption(MARKETING_PHONE_3_C_5_A) || s_uiSystem.hasChosenOption(MARKETING_PHONE_3_C_5_B) || 
                s_uiSystem.hasInterruptedMidSentence(MARKETING_PHONE_9_I) || s_uiSystem.hasInterruptedMidSentence(MARKETING_PHONE_3_C_4_I) ||
                s_uiSystem.hasChosenOption(MARKETING_PHONE_7_C) || s_uiSystem.hasChosenOption(MARKETING_PHONE_10_A) || s_uiSystem.hasChosenOption(MARKETING_PHONE_10_B))
            {
                s_uiSystem.hangupPhone();
                _currentLevelStage = FIRST_DAD_PHONE_STAGE;
                startTimer(s_multiPurpuseTimer);
            }

            break;
        }

        case FIRST_DAD_PHONE_STAGE:
        {
            // After marketing dialogue, wait x seconds and receive dad call
            if (isTimerOngoing(s_multiPurpuseTimer) && !u.isDialogueBeingInterrupted(ONE_DAD_PHONE_9))
            {
                s_multiPurpuseTimer += k_deltaTime;

                if (s_multiPurpuseTimer >= 5.f)
                {
                    s_uiSystem.receivePhoneCallAndPushDialogueOnAnswer(UISystem::DIALOGUE_UNKNOWN_FACE_SPRITE, ONE_DAD_PHONE_1, { ONE_DAD_PHONE_1_I });
                    invalidateTimer(s_multiPurpuseTimer);
                }
            }

            if (u.hasInterruptedMidSentence(ONE_DAD_PHONE_1_I))
            {
                u.pushCellphoneDialogue(ONE_DAD_PHONE_1_I_1, { ONE_DAD_PHONE_1_I_1_A, ONE_DAD_PHONE_1_I_1_B });
            }

            if (u.hasChosenOption(ONE_DAD_PHONE_1_I_1_A) || u.hasChosenOption(ONE_DAD_PHONE_1_I_1_B))
            {
                u.pushCellphoneDialogue(ONE_DAD_PHONE_1_I_2, { ONE_DAD_PHONE_1_I_2_A, ONE_DAD_PHONE_1_I_2_B });
            }

            if (u.hasChosenOption(ONE_DAD_PHONE_1_I_2_A) || u.hasChosenOption(ONE_DAD_PHONE_1_I_2_B))
            {
                u.pushCellphoneDialogue(ONE_DAD_PHONE_1_I_3);
            }

            if (u.hasDialogueFinihsed(ONE_DAD_PHONE_1_I_3))
            {
                u.pushCellphoneDialogue(ONE_DAD_PHONE_1_I_4, { ONE_DAD_PHONE_1_I_4_A, ONE_DAD_PHONE_1_I_4_B });
            }

            if (u.hasChosenOption(ONE_DAD_PHONE_1_I_4_A) || u.hasChosenOption(ONE_DAD_PHONE_1_I_4_B))
            {
                u.pushCellphoneDialogue(ONE_DAD_PHONE_1_I_5);
            }

            if (u.hasDialogueFinihsed(ONE_DAD_PHONE_1_I_5))
            {
                u.pushCellphoneDialogue(ONE_DAD_PHONE_3, { ONE_DAD_PHONE_3_A, ONE_DAD_PHONE_3_B, ONE_DAD_PHONE_3_C });
            }

            if (u.hasDialogueFinihsed(ONE_DAD_PHONE_1))
            {
                u.pushCellphoneDialogue(ONE_DAD_PHONE_2, { ONE_DAD_PHONE_2_A, ONE_DAD_PHONE_2_B});
            }

            if (u.hasChosenOption(ONE_DAD_PHONE_2_A) || u.hasChosenOption(ONE_DAD_PHONE_2_B))
            {
                u.pushCellphoneDialogue(ONE_DAD_PHONE_3, { ONE_DAD_PHONE_3_A, ONE_DAD_PHONE_3_B, ONE_DAD_PHONE_3_C });
            }

            if (u.hasChosenOption(ONE_DAD_PHONE_3_A) || u.hasChosenOption(ONE_DAD_PHONE_3_B) || u.hasChosenOption(ONE_DAD_PHONE_3_C))
            {
                u.pushCellphoneDialogue(ONE_DAD_PHONE_4);
            }

            if (u.hasDialogueFinihsed(ONE_DAD_PHONE_4))
            {
                u.pushCellphoneDialogue(ONE_DAD_PHONE_5, { ONE_DAD_PHONE_5_A, ONE_DAD_PHONE_5_B });
            }

            if (u.hasChosenOption(ONE_DAD_PHONE_5_A) || u.hasChosenOption(ONE_DAD_PHONE_5_B))
            {
                u.pushCellphoneDialogue(ONE_DAD_PHONE_6);
            }

            if (u.hasDialogueFinihsed(ONE_DAD_PHONE_6))
            {
                u.pushCellphoneDialogue(ONE_DAD_PHONE_7);
            }

            if (u.hasDialogueFinihsed(ONE_DAD_PHONE_7))
            {
                u.pushCellphoneDialogue(ONE_DAD_PHONE_8);
            }

            if (u.hasDialogueFinihsed(ONE_DAD_PHONE_8))
            {
                u.pushCellphoneDialogue(ONE_DAD_PHONE_9);
                startTimer(s_multiPurpuseTimer);
            }

            // Dialogue is interrupted by darwin calling us
            if (u._currentDialogue.dialogueType == ONE_DAD_PHONE_9 && isTimerOngoing(s_multiPurpuseTimer))
            {
                s_multiPurpuseTimer += k_deltaTime;
                if (s_multiPurpuseTimer >= 3.1f && !u.isDialogueBeingInterrupted(ONE_DAD_PHONE_9))
                {
                    u.interruptCurrentDialogue();
                    s_camera.doShake(MEGA_SHAKE, 0.f);
                }
            }

            if (u.hasDialogueFinishedInterrupting(ONE_DAD_PHONE_9) && s_multiPurpuseTimer >= 5.5f)
            {
                u.pushCellphoneDialogue(ONE_DAD_PHONE_10, { ONE_DAD_PHONE_10_I });
                invalidateTimer(s_multiPurpuseTimer);
            }

            if (u.hasDialogueFinihsed(ONE_DAD_PHONE_10))
            {
                u.pushCellphoneDialogue(ONE_DAD_PHONE_11, { ONE_DAD_PHONE_11_A, ONE_DAD_PHONE_11_B });
            }

            if (u.hasChosenOption(ONE_DAD_PHONE_11_A) || u.hasChosenOption(ONE_DAD_PHONE_11_B))
            {
                u.pushCellphoneDialogue(ONE_DAD_PHONE_12);
            }

            if (u.hasInterruptedMidSentence(ONE_DAD_PHONE_10_I) || u.hasDialogueFinihsed(ONE_DAD_PHONE_12))
            {
                u.hangupPhone();
                u.popTensionBar();
                _currentLevelStage = GANGSTER_CONFRONTATION_STAGE;
                player.entityState = IDLE_STATE;
            }

            break;
        }

        case GANGSTER_CONFRONTATION_STAGE:
        {
            float distanceToOskarToStartCutscene = 230.f;

            Entity& oskar = getEntityById(s_oskarEntityId);
            float oskarPosition = getComponentFromEntity<TransformComponent>(oskar)->position.x;
            auto* oskarSprite = getComponentFromEntity<SpriteComponent>(oskar);

            Entity& hugo = getEntityById(s_hugoEntityId);

            // Enter cutscene
            if (_confrontStageData.canEnterCutscene && (playerTransform->position.x >= (oskarPosition - distanceToOskarToStartCutscene)))
            {
                player.entityState = ON_CUTSCENE_STATE;
                u.pushTensionBar(UISystem::DIALOGUE_OSKAR_FACE_SPRITE);
                _confrontStageData.canEnterCutscene = false;
                _confrontStageData.canAutoMove = true;
            }

            // Auto move
            if (_confrontStageData.canAutoMove)
            {
                float distanceToOskarToStopMoving = 50.f;
                if (moveEntityUntilXPosition(playerTransform, playerM, playerS, oskarPosition - distanceToOskarToStopMoving))
                {
                    _confrontStageData.canAutoMove = false;
                }
            }

            // Oskar talks when we get near
            float distanceToOskarToStartDialogue = 0.f;
            if (playerTransform->position.x >= (oskarPosition - distanceToOskarToStartCutscene + distanceToOskarToStartDialogue))
            {
                if (_confrontStageData.canDarwinTalk)
                {
                    u.pushEntityDialogue(C_1, { C_1_I });
                    _confrontStageData.canDarwinTalk = false;
                }
            }

            if (u.hasInterruptedMidSentence(C_1_I))
            {
                oskarSprite->flipX = true;
                u.pushEntityDialogue(C_1_I_1, { C_1_I_1_I });
            }

            if (u.hasInterruptedMidSentence(C_1_I_1_I))
            {
                u.pushEntityDialogue(C_2_A_1);
            }

            if (u.hasDialogueFinihsed(C_1_I_1))
            {
                u.pushEntityDialogue(C_1_I_2, { C_2_A, C_2_B, C_2_C });
            }

            if (u.hasDialogueFinihsed(C_1))
            {
                oskarSprite->flipX = true;
                u.pushEntityDialogue(C_2, {C_2_A, C_2_B, C_2_C });
            }

            if (u.hasChosenOption(C_2_A))
            {
                u.pushEntityDialogue(C_2_A_1);
            }
            else if (u.hasChosenOption(C_2_B))
            {
                u.pushEntityDialogue(C_2_B_1);
            }

            // TODO: Add attack rostov and call C_SHOOT_1

            if (u.hasDialogueFinihsed(C_2_A_1) || u.hasDialogueFinihsed(C_2_B_1))
            {
                u.pushEntityDialogue(C_3);
            }

            // Oskar interrupts DARWIN
            if (u.canInterruptDialogue(C_3) && u._currentDialogue.timeSinceDialogueStarted >= 3.5f)
            {
                u.interruptCurrentDialogue(true);
            }

            if (u.hasDialogueFinishedInterrupting(C_3))
            {
                u.pushEntityDialogue(C_3_1, { C_3_1_A, C_3_1_B, C_3_1_C });
            }

            if (u.hasChosenOption(C_3_1_A) || u.hasChosenOption(C_3_1_B))
            {
                u.pushEntityDialogue(C_4);
            }

            if (u.hasDialogueFinihsed(C_4))
            {
                u.pushEntityDialogue(C_4_1, C_4_1_I);
            }

            if (u.hasDialogueFinihsed(C_4_1))
            {
                u.pushEntityDialogue(C_4_2);
            }

            if (u.hasDialogueFinihsed(C_4_2))
            {
                u.pushEntityDialogue(C_4_3, C_4_3_I);
            }

            // Shoot oskar as interruption
            if (u.didChooseDialogueOptionThisFrame(C_4_1_I) || u.didChooseDialogueOptionThisFrame(C_4_3_I))
            {
                player.entityState = IDLE_STATE;
                u.popTensionBar();

                playerA->weaponInHand = ROSTOV_WEAPON_PISTOL_TYPE;
                s_combatSystem.mainCharacterAttackWithWeaponInHand(&player, playerA, playerM, playerTransform, playerS, playerC);
            }

            // Aim gun at oskar
            if (u.didChooseDialogueOptionThisFrame(C_2_C) || u.didChooseDialogueOptionThisFrame(C_3_1_C))
            {
                getComponentFromEntity<AttackingComponent>(player)->weaponInHand = ROSTOV_WEAPON_PISTOL_TYPE;
            }

            if (u.hasChosenOption(C_2_C) || u.hasChosenOption(C_3_1_C))
            {
                player.entityState = IDLE_STATE;
                u.popTensionBar();
                u.pushEntityDialogue(C_AIM_1);
            }

            if (u.hasDialogueFinihsed(C_AIM_1) && !isEntityAlreadyDying(oskar.entityState))
            {
                u.pushEntityDialogue(C_AIM_2);
            }

            // If we aim but don't shoot, oskar will attack us. Only do it once
            bool willAttackRostov = u.hasDialogueFinihsed(C_AIM_2) || u.hasDialogueFinihsed(C_4_3);
            bool isOskarEngagedInCombat = getComponentFromEntity<AttackingComponent>(oskar)->isEngagedInCombat;
            if (willAttackRostov && !isEntityAlreadyDying(oskar.entityState) && !isOskarEngagedInCombat)
            {
                player.entityState = IDLE_STATE;
                u.popTensionBar();

                getComponentFromEntity<AttackingComponent>(oskar)->isEngagedInCombat = true;

                // Since this acts as a tutorial, this npc will not attack right after the first hit
                getComponentFromEntity<AttackingComponent>(oskar)->secondsNeededToAttackAgain = 99.f;
            }

            if (!isEntityAlreadyDying(oskar.entityState) && player.entityState == DAMAGED_STATE && playerS->animationData.currentFrame >= 2)
            {
                if (_confrontStageData.canOskarMockRostov)
                {
                    u.pushEntityDialogue(C_ROSTOV_HURT);
                    _confrontStageData.canOskarMockRostov = false;
                }
            }

            // If the player still didn't shoot oskar, oskar will enter normal combat mode
            if (u.hasDialogueFinihsed(C_ROSTOV_HURT) && !isEntityAlreadyDying(oskar.entityState))
            {
                getComponentFromEntity<AttackingComponent>(oskar)->secondsNeededToAttackAgain = 0.5f;
            }

            if (isEntityAlreadyDying(oskar.entityState) && !_confrontStageData.hasHugoReactedToDeath)
            {
                u.pushEntityDialogue(C_SHOOT_1);
                _confrontStageData.hasHugoReactedToDeath = true;

                // Darwin hides
                Entity& darwin = getEntityById(s_darwinEntityId);
                getComponentFromEntity<TransformComponent>(darwin)->position.y = 120.f;

                // Allow damaging hugo
                getComponentFromEntity<AttackingComponent>(hugo)->canBeAttacked = true;
            }

            bool isHugoEngagedInCombat = getComponentFromEntity<AttackingComponent>(hugo)->isEngagedInCombat;
            if (u.isCurrentDialogue(C_SHOOT_1) && u._currentDialogue.timeSinceFinalCharacterWasDrawn > 1.f && !isHugoEngagedInCombat)
            {
                getComponentFromEntity<AttackingComponent>(hugo)->isEngagedInCombat = true;
            }

            // Prevent spamming to kill hugo
            if (hugo.entityState == DAMAGED_STATE && _confrontStageData.canHugoTalkBeforeDeath)
            {
                // Disable main character attack since darwin will ask us to spare hugo
                playerA->canAttack = false;
            }

            if (isCharacterWaitingToDie(&hugo) && _confrontStageData.canHugoTalkBeforeDeath)
            {
                u.pushEntityDialogue(C_SHOOT_2);
                _confrontStageData.canHugoTalkBeforeDeath = false;

                // Disable main character attack since darwin will ask us to spare hugo
                playerA->canAttack = false;
            }

            // When we press the attack button and hugo is waiting to die, darwin ask us to spare hugo
            if (isCharacterWaitingToDie(&hugo) && s_combatSystem.didMainCharacterTryAttackThisFrame(&player, playerA, playerM, playerS) && _confrontStageData.canDarwinInterrupt)
            {
                // Darwin gets up
                Entity& darwin = getEntityById(s_darwinEntityId);
                getComponentFromEntity<TransformComponent>(darwin)->position.y = getComponentFromEntity<TransformComponent>(darwin)->startingPosition.y;

                if (u._currentDialogue.dialogueType == C_SHOOT_2 && u.canInterruptCurrentDialogue())
                {
                    u.interruptCurrentDialogue(true);
                    _confrontStageData.canDarwinInterrupt = false;
                }
                else
                {
                    u.pushEntityDialogue(C_DARWIN_BEG);
                    playerA->canAttack = true;
                    _confrontStageData.canDarwinInterrupt = false;
                }

                // Player enters cutscene state
                player.entityState = ON_CUTSCENE_STATE;
                u.pushTensionBar(UISystem::DIALOGUE_HUGO_FACE_SPRITE);
            }

            if (u.hasDialogueFinishedInterrupting(C_SHOOT_2))
            {
                u.pushEntityDialogue(C_DARWIN_BEG);
                playerA->canAttack = true;
            }

            if (u.hasDialogueFinihsed(C_DARWIN_BEG))
            {
                u.pushEntityDialogue(C_SHOOT_3, { C_SHOOT_3_A, C_SHOOT_3_B });
            }

            if (u.hasChosenOption(C_SHOOT_3_A))
            {
                playerA->weaponInHand = NO_WEAPON_TYPE;
                startTimer(_confrontStageData.fadeOutToPantryTimer);
            }
            else if (u.didChooseDialogueOptionThisFrame(C_SHOOT_3_B))
            {
                player.entityState = IDLE_STATE;
                u.popTensionBar();

                playerA->weaponInHand = ROSTOV_WEAPON_PISTOL_TYPE;
                s_combatSystem.mainCharacterAttackWithWeaponInHand(&player, playerA, playerM, playerTransform, playerS, playerC);
            }

            if (isTimerOngoing(_confrontStageData.fadeOutToPantryTimer))
            {
                _confrontStageData.fadeOutToPantryTimer += k_deltaTime;
            }

            if ( _confrontStageData.fadeOutToPantryTimer >= 2.f)
            {
                s_renderingSystem._inFrontOfEverythingColor.a = lerp(s_renderingSystem._inFrontOfEverythingColor.a, 255.f, 0.05f);
                u.popTensionBar();

                if (s_renderingSystem._inFrontOfEverythingColor.a > 254)
                {
                    _currentLevelStage = HUGO_INTERROGATION_STAGE;
                }
            }

            break;
        }

        case HUGO_INTERROGATION_STAGE:
        {
            if (isTimerOngoing(_interrogationStageData.startDialogueTimer))
            {
                s_renderingSystem._inFrontOfEverythingColor.a = 255;
                _interrogationStageData.startDialogueTimer += k_deltaTime;
            }

            if (isTimerOngoing(_interrogationStageData.startDialogueTimer) && _interrogationStageData.startDialogueTimer >= 2.f)
            {
                s_darwinDialogueBoxPosittionOffset.x = 17.f;
                invalidateTimer(_interrogationStageData.startDialogueTimer);

                Entity& hugo = getEntityById(s_hugoEntityId);
                getComponentFromEntity<AttackingComponent>(hugo)->canBeAttacked = true;
                u.pushEntityDialogue(I_1);
            }

            if (u.hasDialogueFinihsed(I_1))
            {
                u.pushEntityDialogue(I_2);
            }

            if (u.hasDialogueFinihsed(I_2))
            {
                u.pushEntityDialogue(I_3);
            }

            if (u.hasDialogueFinihsed(I_3))
            {
                u.pushEntityDialogue(I_4);
            }

            if (u.hasDialogueFinihsed(I_4))
            {
                u.pushEntityDialogue(I_5);
            }

            if (u.hasDialogueFinihsed(I_5))
            {
                Entity& darwin = getEntityById(s_darwinEntityId);
                getComponentFromEntity<TransformComponent>(darwin)->position.x = 48.f;

                u.delayNextDialogueFor(3.f);
                u.pushEntityDialogue(I_6);
            }

            if (u.hasDialogueFinihsed(I_6))
            {
                u.pushEntityDialogue(I_7);
            }

            if (u.hasDialogueFinihsed(I_7))
            {
                u.delayNextDialogueFor(2.f);
                u.pushEntityDialogue(I_8, { I_8_A, I_8_B, I_8_C });
            }

            if (u.isDialogueDelayed(I_8))
            {
                s_renderingSystem._inFrontOfEverythingColor.a = lerp(s_renderingSystem._inFrontOfEverythingColor.a, 0, 0.1f);
                if (s_renderingSystem._inFrontOfEverythingColor.a < 50)
                {
                    u.pushTensionBar(UISystem::DIALOGUE_HUGO_FACE_SPRITE);
                }
            }

            if (u.hasChosenOption(I_8_B) || u.hasChosenOption(I_8_C))
            {
                _interrogationStageData.killHugoBeforeInterrogationCounter++;
            }

            if (u.hasDialogueFinihsed(I_8))
            {
                u.pushEntityDialogue(I_9, { I_9_I });
            }

            if (u.hasInterruptedMidSentence(I_9_I))
            {
                _interrogationStageData.killHugoBeforeInterrogationCounter++;
            }

            if (u.hasDialogueFinihsed(I_9) || u.hasInterruptedMidSentence(I_9_I))
            {
                u.pushEntityDialogue(I_10);
            }

            if (u.hasDialogueFinihsed(I_10))
            {
                u.pushEntityDialogue(I_11);
            }

            if (u.hasDialogueFinihsed(I_11))
            {
                u.pushEntityDialogue(I_12, { I_12_A, I_12_B });
            }

            if (u.hasChosenOption(I_12_B))
            {
                _interrogationStageData.killHugoBeforeInterrogationCounter++;
            }

            if (u.hasDialogueFinihsed(I_12))
            {
                _interrogationStageData.canRostovGetNearHugo = true;
            }

            // Auto move
            if (_interrogationStageData.canRostovGetNearHugo)
            {
                float targetRostovX = 116.f;
                if (moveEntityUntilXPosition(playerTransform, playerM, playerS, targetRostovX))
                {
                    _interrogationStageData.canRostovGetNearHugo = false;
                    playerS->flipX = true;
                    
                    u.delayNextDialogueFor(0.2f);
                    u.pushEntityDialogue(I_13, { I_13_A, _interrogationStageData.killHugoBeforeInterrogationCounter >= 2 ? I_13_B_HIGH_TENSION : I_13_B_LOW_TENSION });
                }

                if (playerTransform->position.x >= 46 && !_interrogationStageData.canDarwinGetNearHugo)
                {
                    Entity& darwin = getEntityById(s_darwinEntityId);
                    auto* darwinS = getComponentFromEntity<SpriteComponent>(darwin);
                    darwinS->flipX = false;
                }

                if (abs(playerTransform->position.x - targetRostovX) <= 20.f && !_interrogationStageData.canDarwinGetNearHugo)
                {
                    _interrogationStageData.canDarwinGetNearHugo = true;
                }
            }

            // Auto move darwin
            if (_interrogationStageData.canDarwinGetNearHugo)
            {
                Entity& darwin = getEntityById(s_darwinEntityId);
                auto* darwinT = getComponentFromEntity<TransformComponent>(darwin);
                auto* darwinM = getComponentFromEntity<MovementComponent>(darwin);
                darwinM->maxHorizontalSpeed = 0.5f;
                auto* darwinS = getComponentFromEntity<SpriteComponent>(darwin);
                if (moveEntityUntilXPosition(darwinT, darwinM, darwinS, 90.f))
                {
                    _interrogationStageData.canDarwinGetNearHugo = false;
                }
            }

            if (u.hasChosenOption(I_13_A))
            {
                u.pushEntityDialogue(I_13_A_1, { I_Q_A, I_Q_B, I_Q_C });
            }
            else if (u.hasChosenOption(I_13_B_LOW_TENSION))
            {
                u.delayNextDialogueFor(1.f);
                u.pushEntityDialogue(I_13_B_LOW_TENSION_1);
            }
            else if (u.didChooseDialogueOptionThisFrame(I_13_B_HIGH_TENSION))
            {
                // Shoot as dialogue option
                player.entityState = IDLE_STATE;
                u.popTensionBar();

                playerA->weaponInHand = ROSTOV_WEAPON_PISTOL_TYPE;
                s_combatSystem.mainCharacterAttackWithWeaponInHand(&player, playerA, playerM, playerTransform, playerS, playerC);
            }

            if (u.hasDialogueFinihsed(I_13_B_LOW_TENSION_1))
            {
                u.delayNextDialogueFor(3.f);
                u.pushEntityDialogue(I_13_B_LOW_TENSION_2, { I_Q_A, I_Q_B, I_Q_C });
            }

            if (u.hasChosenOption(I_Q_A) || u.hasChosenOption(I_Q_B) || u.hasChosenOption(I_Q_C))
            {
                u.pushEntityDialogue(I_14);
            }

            if (u.hasDialogueFinihsed(I_14))
            {
                u.pushEntityDialogue(I_15, {I_15_A, I_15_B });
            }

            if (u.hasChosenOption(I_15_A))
            {
                u.pushEntityDialogue(I_15_A_1);
            }
            else if (u.hasChosenOption(I_15_B))
            {
                u.pushEntityDialogue(I_15_B_1);
            }

            if (u.hasDialogueFinihsed(I_15_A_1) || u.hasDialogueFinihsed(I_15_B_1))
            {
                u.pushEntityDialogue(I_16, {I_16_I});
            }

            if (u.hasInterruptedMidSentence(I_16_I))
            {
                u.pushEntityDialogue(I_16_I_1);
            }

            if (u.hasDialogueFinihsed(I_16))
            {
                u.delayNextDialogueFor(2.f);
                u.pushEntityDialogue(I_16_NOT_I);
            }

            if (u.hasDialogueFinihsed(I_16_I_1) || u.hasDialogueFinihsed(I_16_NOT_I))
            {
                u.pushEntityDialogue(I_17, {I_17_I});
            }

            if (u.hasDialogueFinihsed(I_17) || u.hasInterruptedMidSentence(I_17_I))
            {
                u.pushEntityDialogue(I_18, { I_18_I });
            }

            if (u.hasDialogueFinihsed(I_18) || u.hasInterruptedMidSentence(I_18_I))
            {
                u.pushEntityDialogue(I_19);
            }
            if (u.didChooseDialogueOptionThisFrame(I_18_I))
            {
                getComponentFromEntity<AttackingComponent>(player)->weaponInHand = ROSTOV_WEAPON_PISTOL_TYPE;
            }

            if (u.isCurrentDialogue(I_19) && u._currentDialogue.timeSinceDialogueStarted >= 4.f && u.canInterruptDialogue(I_19))
            {
                _interrogationStageData.canWaitDuringPhoneRing = true;
                u.interruptCurrentDialogue(true);
            }

            if (_interrogationStageData.canWaitDuringPhoneRing && u.hasDialogueFinishedInterrupting(I_19))
            {
                u.delayNextDialogueFor(3.f);
                u.pushEntityDialogue(I_20);
                _interrogationStageData.canWaitDuringPhoneRing = false;
            }

            if (u.hasDialogueFinihsed(I_20))
            {
                u.pushEntityDialogue(I_21);
            }

            if (u.hasDialogueFinihsed(I_21))
            {
                u.pushEntityDialogue(I_22, {I_22_A, I_22_B });
            }

            if (u.hasChosenOption(I_22_A))
            {
                _currentLevelStage = PHONE_CONFRONTATION_STAGE;
            }

            if (u.hasChosenOption(I_22_B))
            {
                u.pushEntityDialogue(I_22_B_1, { I_22_B_1_A, I_22_B_1_B, AC_2_C });
                // Prenet it has started to not start phone dialogue
                _phoneStageData.hasStarted = true;
                _currentLevelStage = PHONE_CONFRONTATION_STAGE;
            }

            break;
        }

        case PHONE_CONFRONTATION_STAGE:
        {
            if (!_phoneStageData.hasStarted)
            {
                u.pushEntityDialogue(IC_1);

                // Create hugo phone
                {
                    Entity& hugoPhone = addEntity("hugoPhone", {100.f, 100.f});
                    s_hugoCellphoneEntityId = hugoPhone.id;
                }

                Entity& hugo = getEntityById(s_hugoEntityId);
                getComponentFromEntity<AttackingComponent>(hugo)->canBeAttacked = true;

                _phoneStageData.hasStarted = true;
            }

            if (u.hasDialogueFinihsed(IC_1))
            {
                u.pushEntityDialogue(IC_2);
            }

            if (u.hasDialogueFinihsed(IC_2))
            {
                u.delayNextDialogueFor(2.f);
                u.pushEntityDialogue(IC_3, { IC_3_A, IC_3_B });
            }

            if (u.hasDialogueFinihsed(IC_3))
            {
                u.pushEntityDialogue(IC_4);
            }

            if (u.hasDialogueFinihsed(IC_4))
            {
                u.pushEntityDialogue(IC_5);
            }

            if (u.hasDialogueFinihsed(IC_5))
            {
                u.pushEntityDialogue(IC_6, { IC_6_A, IC_6_B, IC_6_C });
            }

            if (u.hasChosenOption(IC_6_A))
            {
                u.pushEntityDialogue(IC_6_A_1);
            }

            if (u.hasDialogueFinihsed(IC_6_A_1))
            {
                u.pushEntityDialogue(IC_6_A_2);
            }

            if (u.hasChosenOption(IC_6_C))
            {
                u.pushEntityDialogue(IC_6_C_1);
            }

            if (u.hasChosenOption(IC_6_B) || u.hasDialogueFinihsed(IC_6_C_1))
            {
                u.pushEntityDialogue(IC_6_BC_1);
            }

            if (u.hasDialogueFinihsed(IC_6_BC_1))
            {
                u.pushEntityDialogue(IC_6_BC_2);
            }

            if (u.hasDialogueFinihsed(IC_6_A_2) || u.hasDialogueFinihsed(IC_6_BC_2))
            {
                u.pushEntityDialogue(IC_7);
            }

            if (u.hasDialogueFinihsed(IC_7))
            {
                u.pushEntityDialogue(IC_8, { IC_8_A, IC_8_B });
            }

            if (u.hasChosenOption(IC_8_A))
            {
                u.pushEntityDialogue(IC_8_A_1);
            }
            else if (u.hasChosenOption(IC_8_B))
            {
                u.pushEntityDialogue(IC_8_B_1);
            }

            if (u.hasDialogueFinihsed(IC_8_A_1) || u.hasDialogueFinihsed(IC_8_B_1))
            {
                u.pushEntityDialogue(IC_9, { IC_9_A, IC_9_B });
            }

            if (u.hasChosenOption(IC_9_A) || u.hasChosenOption(IC_15_I))
            {
                u.pushEntityDialogue(AC_2, { AC_2_A_SMASH, AC_2_B_SMASH, AC_2_C });
            }

            if (u.hasChosenOption(IC_9_B))
            {
                u.pushEntityDialogue(IC_10);
            }

            if (u.hasDialogueFinihsed(IC_10))
            {
                u.pushEntityDialogue(IC_11);
            }

            if (u.hasDialogueFinihsed(IC_11))
            {
                u.pushEntityDialogue(IC_12);
            }

            if (u.hasDialogueFinihsed(IC_12))
            {
                u.pushEntityDialogue(IC_13);
            }

            if (u.hasDialogueFinihsed(IC_13))
            {
                u.pushEntityDialogue(IC_14);
            }

            if (u.canInterruptDialogue(IC_14) && u._currentDialogue.timeSinceDialogueStarted >= 3.f)
            {
                u.interruptCurrentDialogue(true);
            }

            if (u.hasDialogueFinishedInterrupting(IC_14))
            {
                u.pushEntityDialogue(IC_15, IC_15_I);
            }

            if (u.hasDialogueFinihsed(IC_15))
            {
                u.pushEntityDialogue(IC_16);
            }

            if (u.hasDialogueFinihsed(IC_16))
            {
                u.pushEntityDialogue(IC_17, IC_17_I);
            }

            if (u.didChooseDialogueOptionThisFrame(IC_17_I))
            {
                getComponentFromEntity<AttackingComponent>(player)->weaponInHand = ROSTOV_WEAPON_PISTOL_TYPE;
            }

            if (u.hasDialogueFinihsed(IC_17) || u.hasDialogueFinishedInterrupting(IC_17))
            {
                u.pushEntityDialogue(IC_18);
            }

            if (u.hasDialogueFinihsed(IC_18))
            {
                u.pushEntityDialogue(IC_19, IC_19_I);
            }

            if (u.hasDialogueFinihsed(IC_19))
            {
                u.pushEntityDialogue(IC_20);
            }

            if (u.didChooseDialogueOptionThisFrame(IC_19_I))
            {
                player.entityState = IDLE_STATE;
                u.popTensionBar();

                playerA->weaponInHand = ROSTOV_WEAPON_PISTOL_TYPE;
                s_combatSystem.mainCharacterAttackWithWeaponInHand(&player, playerA, playerM, playerTransform, playerS, playerC);
            }

            if (u.hasDialogueFinihsed(IC_20))
            {
                u.delayNextDialogueFor(1.f);
                u.pushEntityDialogue(AC_1);
            }

            if (u.hasDialogueFinihsed(AC_1))
            {
                u.pushEntityDialogue(AC_2, {AC_2_A, AC_2_B, AC_2_C });
            }

            if (u.didChooseDialogueOptionThisFrame(AC_2_C))
            {
                player.entityState = IDLE_STATE;
                u.popTensionBar();

                playerA->weaponInHand = ROSTOV_WEAPON_PISTOL_TYPE;
                s_combatSystem.mainCharacterAttackWithWeaponInHand(&player, playerA, playerM, playerTransform, playerS, playerC);
            }

            if (u.hasChosenOption(AC_2_A) || u.hasChosenOption(AC_2_B) || u.hasDialogueFinihsed(I_22_B_1_A) || u.hasDialogueFinihsed(I_22_B_1_B))
            {
                u.pushEntityDialogue(AC_3);
            }

            if (u.hasDialogueFinihsed(AC_3))
            {
                u.pushEntityDialogue(AC_4);
            }

            if (u.hasDialogueFinihsed(AC_4))
            {
                u.pushEntityDialogue(AC_5);
            }

            if (u.hasDialogueFinihsed(AC_5))
            {
                u.delayNextDialogueFor(1.f);
                u.pushEntityDialogue(AC_6);
            }

            if (u.hasDialogueFinihsed(AC_6))
            {
                u.pushEntityDialogue(AC_7, {AC_7_A, AC_7_B });
            }

            if (u.didChooseDialogueOptionThisFrame(IC_19_I) || u.didChooseDialogueOptionThisFrame(AC_2_C) || u.didChooseDialogueOptionThisFrame(AC_7_A))
            {
                player.entityState = IDLE_STATE;
                u.popTensionBar();

                playerA->weaponInHand = ROSTOV_WEAPON_PISTOL_TYPE;
                s_combatSystem.mainCharacterAttackWithWeaponInHand(&player, playerA, playerM, playerTransform, playerS, playerC);

                u.delayNextDialogueFor(3.f);
                u.pushEntityDialogue(AC_KILL_1);
            }
            else if (u.hasChosenOption(AC_7_B))
            {
                player.entityState = IDLE_STATE;
                u.popTensionBar();
                playerA->weaponInHand = NO_WEAPON_TYPE;

                u.delayNextDialogueFor(2.f);
                u.pushEntityDialogue(AC_8);
            }

            if (u.hasDialogueFinihsed(AC_8))
            {
                u.pushEntityDialogue(AC_9);
            }

            if (u.hasDialogueFinihsed(AC_KILL_1))
            {
                u.pushEntityDialogue(AC_KILL_2);
            }

            break;
        }

        case GANGSTER_CONFRONTATION_STAGE_OLD:
        {
            Entity& darwin = getEntityById(s_darwinEntityId);
            Entity& hugo = getEntityById(s_hugoEntityId);
            auto* hugoT = getComponentFromEntity<TransformComponent>(hugo);

            Entity& oskar = getEntityById(s_oskarEntityId);

            // Move darwin close to gangsters
            auto* darwinT = getComponentFromEntity<TransformComponent>(darwin);
            auto* darwinS = getComponentFromEntity<SpriteComponent>(darwin);
            auto* darwinM = getComponentFromEntity<MovementComponent>(darwin);

            if (oskar.entityState == DEAD_STATE && !_oldGangsterConfrontationStageData.hasHugoHelpedBrother)
            {
                u.pushEntityDialogue(D_1);
                _oldGangsterConfrontationStageData.hasHugoHelpedBrother = true;
            }

            if (u.hasDialogueFinihsed(D_1))
            {
                entityLookAtAnother(&hugo, &oskar);
                u.pushEntityDialogue(D_2);
            }

            if (u.hasDialogueFinihsed(D_2))
            {
                _oldGangsterConfrontationStageData.canHugoReachBrother = true;
                getComponentFromEntity<AttackingComponent>(hugo)->canBeAttacked = true;
            }

            bool hasRostovAttackedHugo = getComponentFromEntity<AttackingComponent>(hugo)->damageCounter > 0;

            // Interrupt dialogue if we attack hugo
            if (hasRostovAttackedHugo)
            {
                getComponentFromEntity<MovementComponent>(hugo)->isMovingOnFloor = false;
                if (u.isCurrentDialogue(D_2) || u.isCurrentDialogue(D_3) || u.isCurrentDialogue(D_4) || u.isCurrentDialogue(D_5) || u.isCurrentDialogue(D_6))
                {
                    u.destroyCurrentDialogue();
                }
            }

            if (!hasRostovAttackedHugo)
            {
                if (_oldGangsterConfrontationStageData.canHugoReachBrother)
                {
                    // Move hugo until where brother died
                    float oskarXPos = getComponentFromEntity<TransformComponent>(oskar)->position.x + 10.f;
                    if (moveEntityUntilXPosition(getComponentFromEntity<TransformComponent>(hugo), getComponentFromEntity<MovementComponent>(hugo),
                        getComponentFromEntity<SpriteComponent>(hugo), oskarXPos))
                    {
                        u.pushEntityDialogue(D_3);
                        _oldGangsterConfrontationStageData.canHugoReachBrother = false;
                    }
                }

                if (u.hasDialogueFinihsed(D_3))
                {
                    startTimer(_oldGangsterConfrontationStageData.waitToCheckIfOskarIsDead);
                }

                if (isTimerOngoing(_oldGangsterConfrontationStageData.waitToCheckIfOskarIsDead))
                {
                    _oldGangsterConfrontationStageData.waitToCheckIfOskarIsDead += k_deltaTime;
                    if (_oldGangsterConfrontationStageData.waitToCheckIfOskarIsDead >= 2.f)
                    {
                        entityLookAtAnother(&hugo, &player);
                        u.pushEntityDialogue(D_4);
                        invalidateTimer(_oldGangsterConfrontationStageData.waitToCheckIfOskarIsDead);
                    }
                }

                if (u.hasDialogueFinihsed(D_4))
                {
                    u.pushEntityDialogue(D_5);
                }

                if (u.hasDialogueFinihsed(D_5))
                {
                    u.pushEntityDialogue(D_6);
                    _oldGangsterConfrontationStageData.canHugoReachRostov = true;
                }

                if (_oldGangsterConfrontationStageData.canHugoReachRostov)
                {
                    // Move hugo until rostov x pos
                    float rostovXPos = getComponentFromEntity<TransformComponent>(player)->position.x;
                    if (moveEntityUntilXPosition(getComponentFromEntity<TransformComponent>(hugo), getComponentFromEntity<MovementComponent>(hugo),
                        getComponentFromEntity<SpriteComponent>(hugo), rostovXPos))
                    {
                        _oldGangsterConfrontationStageData.canHugoReachRostov = false;
                    }
                }
            }

            if (!_oldGangsterConfrontationStageData.hasDarwinAskedToNotKillHugo)
            {
                bool willHugoDieOnNextHit = canKillyEntityFromCurrentState(hugo.entityState);
                if (willHugoDieOnNextHit)
                {
                    getComponentFromEntity<AttackingComponent>(hugo)->canBeAttacked = false;
                }

                bool isCloseToPretendKillHugo = abs(playerTransform->position.x - hugoT->position.x) < 40.f;
                if (wasAttackKeyPressedThisFrame() && willHugoDieOnNextHit && isCloseToPretendKillHugo)
                {
                    //u.pushTensionBar();
                    player.entityState = ON_CUTSCENE_STATE;
                    u.pushEntityDialogue(D_7);
                    _oldGangsterConfrontationStageData.hasDarwinAskedToNotKillHugo = true;

                    // Darwin should walk near us
                    _oldGangsterConfrontationStageData.canDarwinComeClose = true;
                }
            }

            // This ensures that darwin moves to a correct spot to talk, taking into consideration if hugo is in front or behind darwin
            if (_oldGangsterConfrontationStageData.canDarwinComeClose)
            {
                bool shouldWalkRight = playerTransform->position.x > darwinT->position.x;
                float offsetFromTarget = shouldWalkRight ? 0.f : 45.f;

                float targetPosition = 0.f;
                if (shouldWalkRight)
                {
                    targetPosition = (hugoT->position.x > playerTransform->position.x) ? playerTransform->position.x : hugoT->position.x;
                }
                else
                {
                    targetPosition = (hugoT->position.x > playerTransform->position.x) ? hugoT->position.x : playerTransform->position.x;
                }

                if (moveEntityUntilXPosition(darwinT, darwinM, darwinS, targetPosition + offsetFromTarget))
                {
                    darwinS->flipX = true;
                    u.pushEntityDialogue(D_8);
                    _oldGangsterConfrontationStageData.canDarwinComeClose = false;
                }
            }

            if (u.hasDialogueFinihsed(D_8))
            {
                u.pushEntityDialogue(D_9);
            }

            if (u.hasDialogueFinihsed(D_9))
            {
                u.pushEntityDialogue(D_10);
            }

            if (u.hasDialogueFinihsed(D_10))
            {
                u.pushEntityDialogue(D_11);
            }

            if (u.hasDialogueFinihsed(D_11))
            {
                u.pushEntityDialogue(D_12, { D_12_A, D_12_B });
            }

            if (u.hasChosenOption(D_12_A))
            {
                u.pushEntityDialogue(D_12_A_1);
            }
            else if (u.hasChosenOption(D_12_B))
            {
                u.pushEntityDialogue(D_12_B_1);
            }

            if (u.hasDialogueFinihsed(D_12_A_1))
            {
                u.pushEntityDialogue(D_12_A_2, { D_12_A_2_A, D_12_A_2_B });
            }

            if (u.hasDialogueFinihsed(D_12_B_1))
            {
                u.pushEntityDialogue(D_12_B_2, { D_12_B_2_A, D_12_B_2_B });
            }

            if (u.hasChosenOption(D_12_A_2_A) || u.hasChosenOption(D_12_B_2_A))
            {
                u.pushEntityDialogue(D_13_HIGH_TENSION);
            }

            if (u.hasChosenOption(D_12_A_2_B) || u.hasChosenOption(D_12_B_2_B))
            {
                u.pushEntityDialogue(D_13_LOW_TENSION);
            }

            if (u.hasDialogueFinihsed(D_13_HIGH_TENSION))
            {
                u.pushEntityDialogue(D_14);
            }

            if (u.hasDialogueFinihsed(D_14))
            {
                _currentLevelStage = PHONE_CONFRONTATION_STAGE;
            }

            break;
        }

        case PHONE_CONFRONTATION_STAGE_OLD:
        {
            //Entity& darwin = getEntityById(s_darwinEntityId);
            //Entity& hugo = getEntityById(s_hugoEntityId);

            //if (isTimerOngoing(_oldphoneConfrontationStageData.waitForHugoCallTimer) && !_oldphoneConfrontationStageData.hasHugoPhoneStartedRinging)
            //{
            //    _oldphoneConfrontationStageData.waitForHugoCallTimer += k_deltaTime;
            //    if (_oldphoneConfrontationStageData.waitForHugoCallTimer >= 3.f)
            //    {
            //        _oldphoneConfrontationStageData.hasHugoPhoneStartedRinging = true;
            //        invalidateTimer(_oldphoneConfrontationStageData.waitForHugoCallTimer);
            //        startTimer(_oldphoneConfrontationStageData.lookAtDarwinTimer);
            //    }
            //}

            //if (isTimerOngoing(_oldphoneConfrontationStageData.lookAtDarwinTimer))
            //{
            //    _oldphoneConfrontationStageData.lookAtDarwinTimer += k_deltaTime;
            //    if (_oldphoneConfrontationStageData.lookAtDarwinTimer >= 0.5f)
            //    {
            //        entityLookAtAnother(&player, &darwin);
            //        
            //        if (_oldphoneConfrontationStageData.lookAtDarwinTimer >= 1.5f)
            //        {
            //            u.pushEntityDialogue(E_1);
            //            invalidateTimer(_oldphoneConfrontationStageData.lookAtDarwinTimer);
            //        }
            //    }
            //}

            //if (u.hasDialogueFinihsed(E_1))
            //{
            //    u.pushEntityDialogue(E_2);
            //}

            //if (u.hasDialogueFinihsed(E_2))
            //{
            //    entityLookAtAnother(&player, &hugo);
            //    u.pushEntityDialogue(E_3);
            //}

            //if (u.hasDialogueFinihsed(E_3))
            //{
            //    u.pushEntityDialogue(E_4);
            //}

            //if (u.hasDialogueFinihsed(E_4))
            //{
            //    u.pushEntityDialogue(E_5);
            //}

            //if (u.hasDialogueFinihsed(E_5))
            //{
            //    u.pushEntityDialogue(E_6);
            //}

            //if (u.hasDialogueFinihsed(E_6))
            //{
            //    u.pushEntityDialogue(E_7, {E_7_A, E_7_B });
            //}

            //if (u.hasChosenOption(E_7_A))
            //{
            //    u.pushEntityDialogue(E_7_A_1);
            //}
            //else if (u.hasChosenOption(E_7_B))
            //{
            //    u.pushEntityDialogue(E_N_1);
            //}

            //// Picked up call
            //if (u.hasDialogueFinihsed(E_7_A_1))
            //{
            //    u.pushEntityDialogue(E_7_A_2, {E_7_A_2_A, E_7_A_2_B });
            //}

            //if (u.hasChosenOption(E_7_A_2_A))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_1);
            //}
            //else if (u.hasChosenOption(E_7_A_2_B))
            //{
            //    u.pushEntityDialogue(E_7_A_2_B_1);
            //}

            //if (u.hasDialogueFinihsed(E_7_A_2_A_1))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_2);
            //}

            //if (u.hasDialogueFinihsed(E_7_A_2_A_2) || u.hasDialogueFinihsed(E_7_A_2_B_1))
            //{
            //    startTimer(_oldphoneConfrontationStageData.askForDieselRepeatTimer);
            //}

            //if (isTimerOngoing(_oldphoneConfrontationStageData.askForDieselRepeatTimer))
            //{
            //    _oldphoneConfrontationStageData.askForDieselRepeatTimer += k_deltaTime;
            //    if (_oldphoneConfrontationStageData.askForDieselRepeatTimer >= 2.f)
            //    {
            //        u.pushEntityDialogue(E_7_A_2_A_3, { E_7_A_2_A_3_A, E_7_A_2_A_3_B });
            //        invalidateTimer(_oldphoneConfrontationStageData.askForDieselRepeatTimer);
            //    }
            //}

            //if (u.hasChosenOption(E_7_A_2_A_3_A))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_A_1);
            //}
            //else if (u.hasChosenOption(E_7_A_2_A_3_B))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_B_1);
            //}

            //if (u.hasDialogueFinihsed(E_7_A_2_A_3_B_1))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_B_2);
            //}

            //if (u.hasDialogueFinihsed(E_7_A_2_A_3_B_2))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_B_3);
            //}

            //if (u.hasDialogueFinihsed(E_7_A_2_A_3_B_3))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_B_4, { E_7_A_2_A_3_B_4_A, E_7_A_2_A_3_B_4_B });
            //}

            //if (u.hasChosenOption(E_7_A_2_A_3_B_4_A) || u.hasChosenOption(E_7_A_2_A_3_B_4_B))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_B_5);
            //}

            //if (u.hasDialogueFinihsed(E_7_A_2_A_3_B_5))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_B_6);
            //}

            //if (u.hasDialogueFinihsed(E_7_A_2_A_3_B_6))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_B_7);
            //}

            //if (u.hasDialogueFinihsed(E_7_A_2_A_3_B_7))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_B_8, { E_7_A_2_A_3_B_8_A, E_7_A_2_A_3_B_8_B });
            //}

            //if (u.hasChosenOption(E_7_A_2_A_3_B_8_A) || u.hasChosenOption(E_7_A_2_A_3_B_8_B))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_B_9);
            //}

            //if (u.hasDialogueFinihsed(E_7_A_2_A_3_B_9))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_B_10);
            //}

            //if (u.hasDialogueFinihsed(E_7_A_2_A_3_B_10))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_B_11);
            //}

            //if (u.hasDialogueFinihsed(E_7_A_2_A_3_B_11))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_B_12);
            //}

            //if (u.hasDialogueFinihsed(E_7_A_2_A_3_B_12))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_B_13, { E_7_A_2_A_3_B_13_A, E_7_A_2_A_3_B_13_B });
            //}

            //if (u.hasChosenOption(E_7_A_2_A_3_B_13_A) || u.hasChosenOption(E_7_A_2_A_3_B_13_B))
            //{
            //    u.interruptCurrentDialogue();
            //}

            //if (u.hasDialogueFinishedInterrupting(E_7_A_2_A_3_B_13))
            //{
            //    u.pushEntityDialogue(E_8);
            //}

            //if (u.hasDialogueFinihsed(E_7_A_2_A_3_A_1))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_A_2);
            //}

            //if (u.hasDialogueFinihsed(E_7_A_2_A_3_A_2))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_A_3);
            //}

            //if (u.hasDialogueFinihsed(E_7_A_2_A_3_A_3))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_A_4);
            //}

            //if (u.hasDialogueFinihsed(E_7_A_2_A_3_A_4))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_A_5, { E_7_A_2_A_3_A_5_A, E_7_A_2_A_3_A_5_B });
            //}

            //if (u.hasChosenOption(E_7_A_2_A_3_A_5_A))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_A_5_A_1);
            //}
            //else if (u.hasChosenOption(E_7_A_2_A_3_A_5_B))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_A_5_B_1);
            //}

            //if (u.hasDialogueFinihsed(E_7_A_2_A_3_A_5_B_1))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_A_5_B_2);
            //}

            //if (u.hasDialogueFinihsed(E_7_A_2_A_3_A_5_B_2))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_A_5_B_3);
            //}

            //if (u.hasDialogueFinihsed(E_7_A_2_A_3_A_5_B_3))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_A_5_B_4);
            //}

            //if (u.hasDialogueFinihsed(E_7_A_2_A_3_A_5_B_4))
            //{
            //    u.pushEntityDialogue(E_7_1);
            //    finishHugoConversation(u, player, hugo, _oldphoneConfrontationStageData.canHugoProvokeDarwin);
            //}

            //if (u.hasDialogueFinihsed(E_7_1))
            //{
            //    u.pushEntityDialogue(E_11);
            //}

            //if (u.hasDialogueFinihsed(E_7_A_2_A_3_A_5_A_1))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_A_5_A_2);
            //}

            //if (u.hasDialogueFinihsed(E_7_A_2_A_3_A_5_A_2))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_A_5_A_3, { E_7_A_2_A_3_A_5_A_3_A, E_7_A_2_A_3_A_5_A_3_B, E_7_A_2_A_3_A_5_A_3_C });
            //}

            //if (u.hasChosenOption(E_7_A_2_A_3_A_5_A_3_A) || u.hasChosenOption(E_7_A_2_A_3_A_5_A_3_B) || u.hasChosenOption(E_7_A_2_A_3_A_5_A_3_C))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_A_5_A_4);
            //}

            //if (u.hasDialogueFinihsed(E_7_A_2_A_3_A_5_A_4))
            //{
            //    u.pushEntityDialogue(E_7_A_2_A_3_A_5_A_5, { E_7_A_2_A_3_A_5_A_5_A, E_7_A_2_A_3_A_5_A_5_B });
            //}

            //if (u.hasChosenOption(E_7_A_2_A_3_A_5_A_5_A) || u.hasChosenOption(E_7_A_2_A_3_A_5_A_5_B))
            //{
            //    u.interruptCurrentDialogue();
            //}

            //if (u.hasDialogueFinishedInterrupting(E_7_A_2_A_3_A_5_A_5))
            //{
            //    u.pushEntityDialogue(E_8);
            //}

            //// Not picked up call
            //if (u.hasDialogueFinihsed(E_N_1))
            //{
            //    u.pushEntityDialogue(E_N_2, { E_N_2_A, E_N_2_B });
            //}

            //if (u.hasChosenOption(E_N_2_A))
            //{
            //    u.pushEntityDialogue(E_N_2_A_1, { E_N_2_A_1_A, E_N_2_A_1_B });
            //}

            //if (u.hasChosenOption(E_N_2_B) || u.hasChosenOption(E_N_2_A_1_A) || u.hasChosenOption(E_N_2_A_1_B))
            //{
            //    u.interruptCurrentDialogue();
            //}
            //
            //if (u.hasDialogueFinishedInterrupting(E_N_2) || u.hasDialogueFinishedInterrupting(E_N_2_A_1))
            //{
            //    u.pushEntityDialogue(E_8);
            //}

            //if (u.hasDialogueFinihsed(E_8))
            //{
            //    u.pushEntityDialogue(E_9);
            //}

            //if (u.hasDialogueFinihsed(E_9))
            //{
            //    u.pushEntityDialogue(E_10);
            //}

            //if (u.hasDialogueFinihsed(E_10))
            //{
            //    u.pushEntityDialogue(E_11);
            //    finishHugoConversation(u, player, hugo, _oldphoneConfrontationStageData.canHugoProvokeDarwin);
            //}

            //if (_oldphoneConfrontationStageData.canHugoProvokeDarwin)
            //{
            //    float doorXPos = 70.f;
            //    auto* hugoTransform = getComponentFromEntity<TransformComponent>(hugo);
            //    bool isRostovCloseToDoor = hugoTransform->position.x - playerTransform->position.x >= 70.f;

            //    if (isRostovCloseToDoor)
            //    {
            //        u.pushEntityDialogue(E_12);
            //        _oldphoneConfrontationStageData.canHugoProvokeDarwin = false;
            //    }
            //}

            //if (u.hasDialogueFinihsed(E_12))
            //{
            //    u.pushEntityDialogue(E_13);
            //}

            //if (u.hasDialogueFinihsed(E_13))
            //{
            //    u.pushEntityDialogue(E_14);
            //}

            //if (u.hasDialogueFinihsed(E_14))
            //{
            //    u.pushEntityDialogue(E_15);
            //}

            //if (u.hasDialogueFinihsed(E_15))
            //{
            //    u.pushEntityDialogue(E_16);
            //}

            //if (u.hasDialogueFinihsed(E_16))
            //{
            //    u.pushEntityDialogue(E_17);
            //}

            //if (u.hasDialogueFinihsed(E_17))
            //{
            //    u.pushEntityDialogue(E_18);
            //}

            //if (u.hasDialogueFinihsed(E_18))
            //{
            //    u.pushEntityDialogue(E_19);
            //}

            //if (u.hasDialogueFinihsed(E_19))
            //{
            //    u.pushEntityDialogue(E_20);
            //}

            //if (u.hasDialogueFinihsed(E_20))
            //{
            //    u.pushEntityDialogue(E_21);
            //}

            //bool isHugoDead = hugo.entityState == DEAD_STATE;
            //if (isHugoDead && !_oldphoneConfrontationStageData.hasDarwinComplainedAboutKillingHugo)
            //{
            //    if (u.isCurrentDialogue(E_21))
            //    {
            //        u.interruptCurrentDialogue();
            //    }
            //    else
            //    {
            //        u.pushEntityDialogue(E_22);
            //        _oldphoneConfrontationStageData.hasDarwinComplainedAboutKillingHugo = true;
            //    }

            //    if (u.hasDialogueFinishedInterrupting(E_21))
            //    {
            //        u.pushEntityDialogue(E_22);
            //        _oldphoneConfrontationStageData.hasDarwinComplainedAboutKillingHugo = true;
            //    }
            //}

            //if (u.hasDialogueFinihsed(E_22))
            //{
            //    u.pushEntityDialogue(E_23);
            //}

            //if (u.hasDialogueFinihsed(E_23))
            //{
            //    startTimer(_oldphoneConfrontationStageData.darwinFinalDialogueTimer);
            //}

            //if (isTimerOngoing(_oldphoneConfrontationStageData.darwinFinalDialogueTimer))
            //{
            //    _oldphoneConfrontationStageData.darwinFinalDialogueTimer += k_deltaTime;
            //    if (_oldphoneConfrontationStageData.darwinFinalDialogueTimer >= 3.f)
            //    {
            //        u.pushEntityDialogue(E_24);
            //        invalidateTimer(_oldphoneConfrontationStageData.darwinFinalDialogueTimer);
            //    }
            //}

            break;
        }
    }

    // Dynamic ambient color
    {
        float xPositionWherePlayerIsInsidePantry = 148.f;
        SDL_FColor ambientColorInsidePantry = { 64, 64, 64 };
        SDL_FColor restaurantAmbientColor = { 115, 115, 115 };

        if (playerTransform->position.x > xPositionWherePlayerIsInsidePantry)
        {
            _hasOpenedRestaurantDoor = true;
        }

        bool needsToUpdateShadowsDueToOpenedDoor =  _hasOpenedRestaurantDoor && 
            (s_renderingSystem._currentAmbientColor.r != restaurantAmbientColor.r ||
            s_renderingSystem._currentAmbientColor.g != restaurantAmbientColor.g ||
            s_renderingSystem._currentAmbientColor.b != restaurantAmbientColor.b);

        if (needsToUpdateShadowsDueToOpenedDoor)
        {
            // Change ambient color
            s_renderingSystem.setTargetAmbientColor(restaurantAmbientColor.r, restaurantAmbientColor.g, restaurantAmbientColor.b);

            float k_ambientColorChangeSpeed = 0.025f;
            s_renderingSystem._currentAmbientColor.r = lerp((float)s_renderingSystem._currentAmbientColor.r, (float)s_renderingSystem._targetAmbientColor.r, k_ambientColorChangeSpeed);
            s_renderingSystem._currentAmbientColor.b = lerp((float)s_renderingSystem._currentAmbientColor.b, (float)s_renderingSystem._targetAmbientColor.b, k_ambientColorChangeSpeed);
            s_renderingSystem._currentAmbientColor.g = lerp((float)s_renderingSystem._currentAmbientColor.g, (float)s_renderingSystem._targetAmbientColor.g, k_ambientColorChangeSpeed);

            // Hide shadows when door is opened
            Entity& shadow1 = getEntityById(s_darkenedRoomShadowEntityId);
            auto* s1 = getComponentFromEntity<SpriteComponent>(shadow1);

            Entity& shadow2 = getEntityById(s_bigRoomShadowEntityId);
            auto* s2 = getComponentFromEntity<SpriteComponent>(shadow2);

            s1->color.a = lerp(s1->color.a, 0.f, 0.1f);
            s2->color.a = lerp(s2->color.a, 0.f, 0.1f);
        }
        else
        {
            s_renderingSystem._currentAmbientColor = ambientColorInsidePantry;
        }
    }

    // Update systems
    {
        overrideColliderOffsetsBasedOnCurrentSprite();
        s_characterMovementSystem.update();
        s_combatSystem.update();
        s_animationSystem.update();
        s_crosshairSystem.update();
        s_uiSystem.update();

        Entity& playerEffects = getEntityById(k_playerEffectsEntityId);
        getComponentFromEntity<TransformComponent>(playerEffects)->position = playerTransform->position;
        getComponentFromEntity<SpriteComponent>(playerEffects)->flipX = getComponentFromEntity<SpriteComponent>(player)->flipX;
    }

    float cameraOffsetXFromPlayer = 60.f;

    // After all systems, update camera
    {
        s_camera.minX = s_isInsideRestaurant ? 160 : -320;
        s_camera.maxX = s_isInsideRestaurant ? 630 : 0;
        s_camera.followTargetRatio = 0.06f;

        if (s_camera.canFollowTarget)
        {
            s_camera.targetPosition = { playerTransform->position.x + cameraOffsetXFromPlayer, 90.f };
            s_camera.targetPosition.x = clamp(s_camera.targetPosition.x, s_camera.minX, s_camera.maxX);
        }

        // Zoom for cutscenes. Disabled because it messes up the dialogue :c
        //if (player.entityState == ON_CUTSCENE_STATE)
        //{
        //    s_camera.zoom = lerp(s_camera.zoom, 1.05f, 0.05f);
        //}
        //else
        //{
        //    s_camera.zoom = lerp(s_camera.zoom, 1.f, 0.05f);
        //}

        handleCameraShake(s_camera);

        // Try to catch up with target position
        if (abs(s_camera.targetPosition.x - s_camera.position.x) > 0.5f || abs(s_camera.targetPosition.y - s_camera.position.y) > 0.f)
        {
            s_camera.position = lerp(s_camera.position, s_camera.targetPosition, s_camera.followTargetRatio);
        }
    }

    // Debug
    {
        // TODO: remove, placeholder to place tiles
        /*
        if (wasMouseButtonPressedThisFrame(LEFT))
        {
            IVec2 closestGridPosition = { (int32_t)(s_mousePositionThisFrame.x / 8), (int32_t)(s_mousePositionThisFrame.y / 8) };
            IVec2 gridWorldPosition = { closestGridPosition.x * 8, closestGridPosition.y * 8 };
            createBlockAtPosition(gridWorldPosition);
        }
        */

        // Reset entities
        if (_wasKeyPressedThisFrame(SDL_SCANCODE_Q))
        {
            for (Entity& entity : getAllEntities())
            {
                if (entity.id == k_invalidId || entity.id == k_playerEntityId)
                {
                    continue;
                }

                if (!entityHasComponent<AttackingComponent>(entity))
                {
                    continue;
                }

                entity.entityState = IDLE_STATE;

                auto* t = getComponentFromEntity<TransformComponent>(entity);
                t->position = t->startingPosition;

                auto* a = getComponentFromEntity<AttackingComponent>(entity);
                a->damageCounter = 0;
                a->numberOfHitsToDie = 2;

                if (entity.id == s_hugoEntityId)
                {
                    a->isEngagedInCombat = true;
                    a->canBeAttacked = true;
                    getComponentFromEntity<MovementComponent>(entity)->maxHorizontalSpeed = 1.3f;
                }
            }
        }

        // Debug level blocks
        //if (_wasKeyPressedThisFrame(SDL_SCANCODE_O))
        //{
        //    D_LOG(LOG, "--------------");
        //    for (Entity& entity : getAllEntities())
        //    {
        //        if (entity.id == k_invalidId)
        //        {
        //            continue;
        //        }

        //        if (entityHasComponent<RectColliderComponent>(entity) && getComponentFromEntity<RectColliderComponent>(entity)->isLevelGeometry)
        //        {
        //            auto* t = getComponentFromEntity<TransformComponent>(entity);
        //            D_LOG(LOG, "createBlockAtPosition({ %i, %i});", (int)t->position.x, (int)t->position.y);
        //        }
        //    }
        //}

        // Toggle imgui
        if (_wasKeyPressedThisFrame(SDL_SCANCODE_TAB))
        {
            s_isImGuiOpen = !s_isImGuiOpen;
        }

        if (s_isImGuiOpen)
        {
            return;
        }

        // Destroy dialogue and reconstruct
        if (_wasKeyPressedThisFrame(SDL_SCANCODE_I))
        {
            D_LOG(LOG, "Dialogue recreated");
            s_uiSystem._cellphone.state = UISystem::CELLPHONE_TALKING;
            s_uiSystem.pushCellphoneDialogue(MARKETING_PHONE_1);
            _currentLevelStage = MARKETING_PHONE_STAGE;
            //startTimer(s_multiPurpuseTimer);
            u._playerTension = 0;
        }

        // Recreate current dialogue
        if (_wasKeyPressedThisFrame(SDL_SCANCODE_O))
        {
            //_currentLevelStage = FIRST_DAD_PHONE_STAGE;
            //s_uiSystem.pushCellphoneDialogue(ONE_DAD_PHONE_12);

            //Entity& oskar = getEntityById(s_oskarEntityId);
            //Entity& darwin = getEntityById(s_darwinEntityId);
            //Entity& hugo = getEntityById(s_hugoEntityId);

            //oskar.entityState = IDLE_STATE;

            //float oskarXPosition = 559.f;
            //getComponentFromEntity<TransformComponent>(oskar)->position.x = oskarXPosition;
            //getComponentFromEntity<SpriteComponent>(oskar)->flipX = true;
            //getComponentFromEntity<AttackingComponent>(oskar)->isEngagedInCombat = false;

            //// Hide shadows when door is opened
            //_hasOpenedRestaurantDoor = false;
            //Entity& shadow1 = getEntityById(s_darkenedRoomShadowEntityId);
            //auto* s1 = getComponentFromEntity<SpriteComponent>(shadow1);
            //s1->color.a = 255;

            //Entity& shadow2 = getEntityById(s_bigRoomShadowEntityId);
            //auto* s2 = getComponentFromEntity<SpriteComponent>(shadow2);
            //s2->color.a = 255;

            //_confrontStageData.reset();

            //playerTransform->position.x = 67.f;

            //getComponentFromEntity<AttackingComponent>(player)->weaponInHand = NO_WEAPON_TYPE;

            /*_currentLevelStage = GANGSTER_CONFRONTATION_STAGE;
            _confrontStageData.reset();

            Entity& oskar = getEntityById(s_oskarEntityId);
            Entity& darwin = getEntityById(s_darwinEntityId);
            Entity& hugo = getEntityById(s_hugoEntityId);

            oskar.entityState = IDLE_STATE;
            hugo.entityState = IDLE_STATE;

            getComponentFromEntity<AttackingComponent>(hugo)->isEngagedInCombat = false;
            getComponentFromEntity<AttackingComponent>(hugo)->shouldWaitToDie = true;
            getComponentFromEntity<AttackingComponent>(oskar)->isEngagedInCombat = false;

            getComponentFromEntity<TransformComponent>(oskar)->position.x = 559.f;
            getComponentFromEntity<TransformComponent>(hugo)->position.x = 652.f;
            getComponentFromEntity<TransformComponent>(hugo)->scale = { 1.f, 1.f };

            playerTransform->position.x = 509.f;
            playerS->flipX = false;

            playerA->weaponInHand = NO_WEAPON_TYPE;
            playerA->canAttack = true;*/

            //_currentLevelStage = HUGO_INTERROGATION_STAGE;
            //s_uiSystem.pushEntityDialogue(I_19);
            //s_renderingSystem._inFrontOfEverythingColor.a = 0;

            //Entity& darwin = getEntityById(s_darwinEntityId);
            //getComponentFromEntity<TransformComponent>(darwin)->position.x = 48.f;

            //getComponentFromEntity<TransformComponent>(player)->position.x = 114.f;
            //playerS->flipX = true;

            playerA->weaponInHand = ROSTOV_WEAPON_PISTOL_TYPE;
            u.pushTensionBar(UISystem::DIALOGUE_HUGO_FACE_SPRITE);
            player.entityState = ON_CUTSCENE_STATE;

            u.pushEntityDialogue(AC_5);

            //s_uiSystem.pushCellphoneDialogue(s_uiSystem._currentDialogue.dialogueType, { s_uiSystem._dialogueOptions[0].dialogueType,
            //    s_uiSystem._dialogueOptions[1].dialogueType, s_uiSystem._dialogueOptions[2].dialogueType });
        }

        if (_wasKeyPressedThisFrame(SDL_SCANCODE_P))
        {
           /* Entity& oskar = getEntityById(s_oskarEntityId);
            oskar.entityState = IDLE_STATE;
            getComponentFromEntity<SpriteComponent>(oskar)->flipX = true;

            player.entityState = ON_CUTSCENE_STATE;
            getComponentFromEntity<AttackingComponent>(player)->weaponInHand = NO_WEAPON_TYPE;*/

            _currentLevelStage = HUGO_INTERROGATION_STAGE;
            u.pushEntityDialogue(I_5);
        }

        // Debug to not have to wait x seconds for things to happen
        if (_wasKeyPressedThisFrame(SDL_SCANCODE_K))
        {
            s_multiPurpuseTimer = 100.f;
        }
    }
}

void Level::render(float renderAlpha)
{
    s_renderingSystem.render(renderAlpha);
    s_uiSystem.render(&s_renderingSystem);
    s_debugCollidersSystem.render();
    s_uiSystem.debugColliders();
    s_renderingSystem.renderCrosshair(renderAlpha);
}

void debugFunction()
{
    if (s_uiSystem._playerTension >= k_maxTension)
    {
        s_uiSystem._playerTension = 0;
        return;
    }

    if (s_uiSystem._enemyTension >= k_maxTension)
    {
        s_uiSystem._enemyTension = 0;
        return;
    }

    s_uiSystem._playerTension += 10;
    s_uiSystem._enemyTension += 20;
}

void Level::imguiRender()
{
    ImGui::SetMouseCursor(s_isImGuiOpen ? ImGuiMouseCursor_Arrow : ImGuiMouseCursor_None);

    // TODO: see if it causes issues. this will overlap crosshair alpha blending
    Entity& crosshair = getEntityById(k_crosshairEntityId);
    getComponentFromEntity<SpriteComponent>(crosshair)->color.a = s_isImGuiOpen ? 0 : CrosshairSystem::s_corsshairOpacity;

    if (!s_isImGuiOpen)
    {
        return;
    }

    ImGuiIO& io = ImGui::GetIO();

    // Misc panel
    {
        ImGui::Begin("Misc");

        Entity& player = getEntityById(k_playerEntityId);

        auto* movement = getComponentFromEntity<MovementComponent>(player);
        auto* collider = getComponentFromEntity<RectColliderComponent>(player);

        ImGui::TextColored({ 255, 255, 0, 0.2 }, "Press [Tab] to close panel");

        ImGui::SeparatorText("Horizontal");

        ImGui::SliderFloat("Player Acceleration", &(movement->runAcceleration), 1, 30);
        ImGui::SliderFloat("Player Friction", &(movement->friction), 0.5f, 20.f);
        ImGui::SliderFloat("Player Max Horizontal Speed", &(movement->maxHorizontalSpeed), 0.1f, 10.f);
        ImGui::SliderFloat("Player Coyote time", &(movement->coyoteTime), 0.f, 1.f);

        ImGui::SeparatorText("Vertical");

        ImGui::SliderFloat("Player Max V Speed", &(movement->maxVerticalSpeed), 0.1f, 5.f);
        ImGui::SliderFloat("Player Jump Speed", &(movement->jumpSpeed), 0.1f, 5.f);
        ImGui::SliderFloat("Player Gravity", &(movement->gravity), 5.f, 20.f);
        ImGui::SliderFloat("Air friction", &(movement->airFriction), 1.f, 5.f);

        ImGui::SeparatorText("Misc");

        ImGui::Text("Character state: %s", getEntityStateAsString(player.entityState));

        ImGui::Text("Player is %s grounded", movement->isGrounded ? "" : "not");

        ImGui::Text("Player Collider X Offset: %i", collider->collider.topLeftPointOffset.x);
        ImGui::Text("Player Collider Y Offset: %i", collider->collider.topLeftPointOffset.y);

        ImGui::Text("Player timeSinceLeftPlatform: %f", movement->timeSinceLeftPlatform);
        ImGui::Text("Player Speed X: %f", getComponentFromEntity<MovementComponent>(player)->currentSpeed.x);
        ImGui::Text("Player Speed Y: %f", getComponentFromEntity<MovementComponent>(player)->currentSpeed.y);
        ImGui::Text("Player X: %f", getComponentFromEntity<TransformComponent>(player)->position.x);
        ImGui::Text("Player Y: %f", getComponentFromEntity<TransformComponent>(player)->position.y);

        Vec2 mouseWorldPosition = convertScreenPositionToCameraSpace(s_mousePositionThisFrameInScreenSpace);
        ImGui::Text("Mouse World X: %f", mouseWorldPosition.x);
        ImGui::Text("Mouse World Y: %f", mouseWorldPosition.y);
        ImGui::Text("Mouse Screen X: %f", s_mousePositionThisFrameInScreenSpace.x);
        ImGui::Text("Mouse Screen Y: %f", s_mousePositionThisFrameInScreenSpace.y);

        ImGui::Checkbox("Debug colliders", &s_debugCollidersEnabled);
        ImGui::Checkbox("Debug UI colliders", &s_debugUICollidersEnabled);
        ImGui::Checkbox("Debug grid", &s_debugGridEnabled);

        ImGui::Text("Average %.1f FPS", io.Framerate);
        ImGui::Text("V-sync is %s", s_vsyncEnabled ? "enabled" : "disabled");

        if (ImGui::Button("Add Debug White Entity"))
        {
            Entity& entity = addEntity("debugEntity", getComponentFromEntity<TransformComponent>(player)->position);
            addComponentToEntity<SpriteComponent>(entity)->setupSpriteForLayer(WHITE_ONE_BY_ONE_SPRITE, BEHIND_LIGHTS_LAYER);
        }

        if (ImGui::Button("Iterate on last added entity"))
        {
            Entity& e = addEntity("debugEntity");

            //_oldGangsterConfrontationStageData.canDarwinComeClose = true;

            //player.entityState = IDLE_STATE;
            //Entity& hugo = getEntityById(s_hugoEntityId);
            //getComponentFromEntity<TransformComponent>(hugo)->position.x = getComponentFromEntity<TransformComponent>(player)->position.x;

            //getComponentFromEntity<TransformComponent>(hugo)->position.x += 4.f;
            //Entity& entity = getLastAddedEntity();
            //getComponentFromEntity<SpriteComponent>(entity)->setupSpriteForLayer(GANGSTER_OSKAR_SPRITE, CHARACTERS_LAYER);
            //addComponentToEntity<MovementComponent>(entity);
            //addComponentToEntity<RectColliderComponent>(entity)->collider = RectCollider({ 0,0 }, { 13, 19 });
            //getComponentFromEntity<TransformComponent>(entity)->position = { 270.f, 100.f };

              //Entity& darwin = getEntityById(s_darwinEntityId);
            //getComponentFromEntity<TransformComponent>(darwin)->position = {293.f, 117.f };
            //getComponentFromEntity<SpriteComponent>(darwin)->flipX = true;
        }

        ImGui::SeparatorText("Levels");

        static int s_levelStageToChangeTo = MARKETING_PHONE_STAGE;
        ImGui::Combo("Level Stages", &s_levelStageToChangeTo, s_levelStagesString);
        if (ImGui::Button("Change to selected level stage"))
        {
            s_uiSystem.destroyCurrentDialogue();
            s_uiSystem.popTensionBar();

            switch (s_levelStageToChangeTo)
            {
            case MARKETING_PHONE_STAGE:
                _currentLevelStage = MARKETING_PHONE_STAGE;
                s_uiSystem.pushCellphoneDialogue(MARKETING_PHONE_1);
                s_uiSystem._cellphone.state = s_uiSystem.CELLPHONE_TALKING;
                s_uiSystem._playerTension = 0;
                break;
            case FIRST_DAD_PHONE_STAGE:
                _currentLevelStage = FIRST_DAD_PHONE_STAGE;
                s_uiSystem.pushCellphoneDialogue(ONE_DAD_PHONE_1, { ONE_DAD_PHONE_1_I });
                s_uiSystem._cellphone.state = s_uiSystem.CELLPHONE_TALKING;
                s_uiSystem._playerTension = 80;
                break;
            case GANGSTER_CONFRONTATION_STAGE:
            {
                _currentLevelStage = GANGSTER_CONFRONTATION_STAGE;
                s_uiSystem._cellphone.state = s_uiSystem.CELLPHONE_NOT_VISIBLE_STATE;

                Entity& darwin = getEntityById(s_darwinEntityId);
                getComponentFromEntity<TransformComponent>(darwin)->position = { 293.f, 117.f };
                getComponentFromEntity<SpriteComponent>(darwin)->flipX = true;

                Entity& player = getEntityById(k_playerEntityId);
                getComponentFromEntity<TransformComponent>(player)->position.x = getComponentFromEntity<TransformComponent>(player)->startingPosition.x;
                player.entityState = IDLE_STATE;

                Entity& oskar = getEntityById(s_oskarEntityId);
                getComponentFromEntity<TransformComponent>(oskar)->position = getComponentFromEntity<TransformComponent>(oskar)->startingPosition;
                getComponentFromEntity<AttackingComponent>(oskar)->damageCounter = 0;
                oskar.entityState = IDLE_STATE;

                Entity& hugo = getEntityById(s_hugoEntityId);
                getComponentFromEntity<TransformComponent>(hugo)->position = getComponentFromEntity<TransformComponent>(hugo)->startingPosition;
                getComponentFromEntity<SpriteComponent>(hugo)->flipX = true;
                getComponentFromEntity<AttackingComponent>(hugo)->damageCounter = 0;
                getComponentFromEntity<AttackingComponent>(hugo)->canBeAttacked = false;
                hugo.entityState = IDLE_STATE;

                _oldGangsterConfrontationStageData.reset();

                break;
            }
            case HUGO_INTERROGATION_STAGE:
            {
                Entity& player = getEntityById(k_playerEntityId);
                player.entityState = ON_CUTSCENE_STATE;
                getComponentFromEntity<TransformComponent>(player)->position.x = 6.f;

                Entity& darwin = getEntityById(s_darwinEntityId);
                getComponentFromEntity<TransformComponent>(darwin)->position.x = 151.f;
                auto* s = getComponentFromEntity<SpriteComponent>(darwin);
                s->layer = CHARACTERS_LAYER;
                s->flipX = true;
                addComponentToEntity<MovementComponent>(darwin);
                addComponentToEntity<AttackingComponent>(darwin);

                Entity& hugo = getEntityById(s_hugoEntityId);
                hugo.entityState = DAMAGED_STATE;
                getComponentFromEntity<TransformComponent>(hugo)->position.x = 87.f;
                getComponentFromEntity<SpriteComponent>(hugo)->flipX = false;
                auto* hugoA = getComponentFromEntity<AttackingComponent>(hugo);
                hugoA->shouldWaitToDie = true;
                hugoA->damageCounter = hugoA->numberOfHitsToDie;

                Entity& table = getEntityById(s_pantryTableEntityId);
                getComponentFromEntity<SpriteComponent>(table)->color.a = 0;

                Entity& restaurantChair = getEntityById(s_resturantChairEntityId);
                getComponentFromEntity<SpriteComponent>(restaurantChair)->color.a = 0;

                Entity& pantryChair = addEntity("pantryChair", { 150.f, 121.f });
                auto* pantryChairS = addComponentToEntity<SpriteComponent>(pantryChair);
                pantryChairS->setupSpriteForLayer(PANTRY_CHAIR_SPRITE, BEHIND_LIGHTS_LAYER);
                pantryChairS->flipX = true;
                createOrReplaceAndAssignBakedHighlightForEntity(&pantryChair);

                _currentLevelStage = HUGO_INTERROGATION_STAGE;
                _interrogationStageData.reset();

                break;  
            }
            case PHONE_CONFRONTATION_STAGE:
            {
                _currentLevelStage = PHONE_CONFRONTATION_STAGE;

                s_uiSystem._cellphone.state = s_uiSystem.CELLPHONE_NOT_VISIBLE_STATE;
                s_uiSystem.pushTensionBar(UISystem::DIALOGUE_UNKNOWN_FACE_SPRITE);

                Entity& player = getEntityById(k_playerEntityId);
                player.entityState = ON_CUTSCENE_STATE;
                getComponentFromEntity<TransformComponent>(player)->position.x = 116.f;
                getComponentFromEntity<SpriteComponent>(player)->flipX = true;

                Entity& darwin = getEntityById(s_darwinEntityId);
                getComponentFromEntity<TransformComponent>(darwin)->position.x = 90.f;
                auto* s = getComponentFromEntity<SpriteComponent>(darwin);
                s->layer = CHARACTERS_LAYER;
                addComponentToEntity<MovementComponent>(darwin);
                addComponentToEntity<AttackingComponent>(darwin);

                Entity& hugo = getEntityById(s_hugoEntityId);
                hugo.entityState = DAMAGED_STATE;
                getComponentFromEntity<TransformComponent>(hugo)->position.x = 87.f;
                getComponentFromEntity<SpriteComponent>(hugo)->flipX = false;
                auto* hugoA = getComponentFromEntity<AttackingComponent>(hugo);
                hugoA->shouldWaitToDie = true;
                hugoA->damageCounter = hugoA->numberOfHitsToDie;

                Entity& table = getEntityById(s_pantryTableEntityId);
                getComponentFromEntity<SpriteComponent>(table)->color.a = 0;

                Entity& restaurantChair = getEntityById(s_resturantChairEntityId);
                getComponentFromEntity<SpriteComponent>(restaurantChair)->color.a = 0;

                Entity& pantryChair = addEntity("pantryChair", { 150.f, 121.f });
                auto* pantryChairS = addComponentToEntity<SpriteComponent>(pantryChair);
                pantryChairS->setupSpriteForLayer(PANTRY_CHAIR_SPRITE, BEHIND_LIGHTS_LAYER);
                pantryChairS->flipX = true;
                createOrReplaceAndAssignBakedHighlightForEntity(&pantryChair);

                _currentLevelStage = PHONE_CONFRONTATION_STAGE;
                _phoneStageData.reset();
                break;
            }
            case FREE_STAGE:
                Entity& player = getEntityById(k_playerEntityId);
                player.entityState = IDLE_STATE;
                s_uiSystem.hangupPhone();
            }
        }

        if (ImGui::ColorEdit3("Ambient Color", s_renderingSystem._debugAmbientColorPicker, ImGuiColorEditFlags_NoInputs))
        {
            s_renderingSystem.setTargetAmbientColor(s_renderingSystem._debugAmbientColorPicker[0] * 255,
                s_renderingSystem._debugAmbientColorPicker[1] * 255,
                s_renderingSystem._debugAmbientColorPicker[2] * 255);
        }


        ImGui::Checkbox("Toogle Camera Follow Player", &s_camera.canFollowTarget);
        ImGui::DragFloat("Camera Pos X", &s_camera.targetPosition.x);
        ImGui::DragFloat("Camera Pos Y", &s_camera.targetPosition.y);
        ImGui::DragFloat("Camera zoom", &s_camera.zoom, 0.01f, 1.f, 2.f);
        if (ImGui::Button("Reset camera"))
        {
            s_camera.canFollowTarget = true;
            s_camera.zoom = 1.f;
        }

        ImGui::PushStyleColor(ImGuiCol_Button, (ImVec4)ImColor::HSV(4 / 7.0f, 0.6f, 0.6f));
        if (ImGui::Button("Reload Atlas"))
        {
            s_renderingSystem.reloadAtlas(GAME_ATLAS);
        }
        ImGui::PopStyleColor();

        ImGui::End();
    }

    // Entity Inspector
    {
        ImGui::SetNextWindowSize(ImVec2(430, 450), ImGuiCond_FirstUseEver);
        ImGui::Begin("Entity Looker");

        static Entity* selectedEntityToInspect = nullptr;
        static bool isSelectedEntityOutlineVisible = false;

        // Left side -> entities tree
        {
            static char name[256] = "";
            ImGui::SetNextItemWidth(130);
            ImGui::InputTextWithHint("##", "Enter entity name", name, IM_ARRAYSIZE(name));
            ImGui::SameLine();
            if (ImGui::Button("Add entity"))
            {
                addEntity(name);
                name[0] = '\0';
            }

            ImGui::SameLine();

            ImGui::PushStyleColor(ImGuiCol_Button, (ImVec4)ImColor::HSV(2 / 7.0f, 0.6f, 0.6f));
            if (ImGui::Button("Copy all changes to clipboard"))
            {
                copyAllChangesToClipboard();
            }
            ImGui::PopStyleColor();

            ImGui::SameLine();

            if (ImGui::Button("Debug"))
            {
                debugFunction();
            }

            ImGui::BeginChild("##tree", ImVec2(300, 0), ImGuiChildFlags_ResizeX | ImGuiChildFlags_Borders | ImGuiChildFlags_NavFlattened);
            if (ImGui::BeginTable("##bg", 1, ImGuiTableFlags_RowBg))
            {
                if (selectedEntityToInspect && isSelectedEntityOutlineVisible)
                {
                    Vec2 position = getComponentFromEntity<TransformComponent>(*selectedEntityToInspect)->position;
                    auto* s = entityHasComponent<SpriteComponent>(*selectedEntityToInspect) ? getComponentFromEntity<SpriteComponent>(*selectedEntityToInspect) : nullptr;
                    IVec2 debugSize = s ? s->getCurrentSize() : IVec2(1, 1);

                    RectCollider outline = { {0,0}, debugSize };
                    DebugSystem::debugRect(position, outline, { 255, 135, 0 });
                }

                for (Entity& entity : getAllEntities())
                {
                    if (entity.id == k_invalidId)
                    {
                        continue;
                    }

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::PushID(entity.id);

                    ImGuiTreeNodeFlags treeFlags = ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen | ImGuiTreeNodeFlags_SpanFullWidth;

                    bool isSelectedEntity = selectedEntityToInspect && (selectedEntityToInspect->id == entity.id);
                    if (isSelectedEntity)
                    {
                        treeFlags |= ImGuiTreeNodeFlags_Selected;
                    }

                    ImGui::TreeNodeEx(entity.debugName, treeFlags);

                    if (ImGui::IsItemFocused())
                    {
                        selectedEntityToInspect = &entity;
                        isSelectedEntityOutlineVisible = true;
                    }

                    ImGui::PopID();
                }
                ImGui::EndTable();
            }
            ImGui::EndChild();
        }

        ImGui::SameLine();

        // Right Side -> Properties
        ImGui::BeginGroup();
        if (selectedEntityToInspect)
        {
            ImGui::Text("Entity: %s", selectedEntityToInspect->debugName);
            ImGui::Text("Entity State: %s", getEntityStateAsString(selectedEntityToInspect->entityState));
            ImGui::Text("Entity Type: %s", getEntityTypeAsString(selectedEntityToInspect->entityType));
            ImGui::TextDisabled("Id: %i", selectedEntityToInspect->id);

            ImGui::PushStyleColor(ImGuiCol_Button, (ImVec4)ImColor::HSV(5 / 7.0f, 0.6f, 0.6f));
            if (ImGui::Button("Toggle Focus"))
            {
                s_camera.canFollowTarget = !s_camera.canFollowTarget;

                if (!s_camera.canFollowTarget)
                {
                    s_camera.targetPosition.x = getComponentFromEntity<TransformComponent>(*selectedEntityToInspect)->position.x;
                }
            }
            ImGui::PopStyleColor();

            ImGui::SameLine();

            ImGui::PushStyleColor(ImGuiCol_Button, (ImVec4)ImColor::HSV(6 / 7.0f, 0.6f, 0.6f));
            if (ImGui::Button("Toggle Outline"))
            {
                isSelectedEntityOutlineVisible = !isSelectedEntityOutlineVisible;
            }
            ImGui::PopStyleColor();

            if (startInspectorComponentSection<TransformComponent>(selectedEntityToInspect))
            {
                auto* t = getComponentFromEntity<TransformComponent>(*selectedEntityToInspect);
                inspectFloatProperty("position.x", &t->position.x, selectedEntityToInspect);
                inspectFloatProperty("position.y", &t->position.y, selectedEntityToInspect);
                inspectFloatProperty("scale.x", &t->scale.x, selectedEntityToInspect);
                inspectFloatProperty("scale.y", &t->scale.y, selectedEntityToInspect);

                endInspectorComponentSection();
            }

            if (startInspectorComponentSection<SpriteComponent>(selectedEntityToInspect))
            {
                auto* s = getComponentFromEntity<SpriteComponent>(*selectedEntityToInspect);
                inspectColorProperty("color", &s->color, selectedEntityToInspect);
                inspectEnumProperty("layer", &s->layer, s_allLayersAsString, selectedEntityToInspect);
                inspectSpriteProperty("sprite", s, selectedEntityToInspect);
                inspectBoolProperty("flipX", &s->flipX, selectedEntityToInspect);

                inspectIntProperty("collidertopLeftPointOffset.x", &s->collidertopLeftPointOffset.x, selectedEntityToInspect);
                inspectIntProperty("collidertopLeftPointOffset.y", &s->collidertopLeftPointOffset.y, selectedEntityToInspect);

                endInspectorComponentSection();
            }

            if (startInspectorComponentSection<RectColliderComponent>(selectedEntityToInspect))
            {
                auto* c = getComponentFromEntity<RectColliderComponent>(*selectedEntityToInspect);

                inspectIntProperty("size.x", &c->collider.size.x, selectedEntityToInspect);
                inspectIntProperty("size.y", &c->collider.size.y, selectedEntityToInspect);
                inspectBoolProperty("isLevelGeometry", &c->isLevelGeometry, selectedEntityToInspect);

                endInspectorComponentSection();
            }
            
            if (startInspectorComponentSection<MovementComponent>(selectedEntityToInspect))
            {
                endInspectorComponentSection();
            }

            if (startInspectorComponentSection<AttackingComponent>(selectedEntityToInspect))
            {
                endInspectorComponentSection();
            }
        }
        ImGui::EndGroup();
        ImGui::End();
    }
}
