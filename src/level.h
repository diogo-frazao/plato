#pragma once

#include "core/entityManager.h"
#include "core/componentManager.h"
#include "core/systems.h"

#include "components.h"
#include "core/lib.h"
#include "core/input.h"

#include <SDL3/SDL_rect.h>

// Systems Globals
inline EntityManager s_entityManager;
inline ComponentManager s_componentManager;

inline SavePreviousPositionSystem s_savePositionSystem;
inline RenderingSystem s_renderingSystem;
inline AnimationSystem s_animationSystem;
inline MovementSystem s_characterMovementSystem;
inline DebugSystem s_debugCollidersSystem;
inline CrosshairSystem s_crosshairSystem;
inline CombatSystem s_combatSystem;
inline UISystem s_uiSystem;

template<typename T>
bool entityHasComponent(Entity& entity)
{
	return s_componentManager.entityHasComponent<T>(entity);
}

template<typename T>
T* addComponentToEntity(Entity& entity)
{
	return s_componentManager.addComponentToEntity<T>(entity);
}

template<typename T>
void removeComponentFromEntity(Entity& entity)
{
	return s_componentManager.removeComponentFromEntity<T>(entity);
}

template<typename T>
T* getComponentFromEntity(Entity& entity)
{
	return s_componentManager.getComponentFromEntity<T>(entity);
}

inline Entity& getLastAddedEntity()
{
	return s_entityManager._entities[s_entityManager._lastValidEntityId];
}

inline Entity& addEntity(const char* debugName, Vec2 position = Vec2(), EntityType type = DEFAULT_ENTITY_TYPE)
{
	Entity& entity = s_entityManager.addEntity();
	entity.entityType = type;

	strncpy(entity.debugName, debugName, k_entityMaxNameCharacters);
	auto* t = addComponentToEntity<TransformComponent>(entity);
	t->position = position;
	t->previousPosition = position;
	t->startingPosition = position;
	return entity;
}

inline void clearEntityComponentsBitmask(Entity& entity)
{
	s_entityManager.clearEntityComponentBitmask(entity);
}

inline std::array<Entity, k_maxNumberOfEntities>& getAllEntities()
{
	return s_entityManager._entities;
}

inline Entity& getEntityById(uint32_t id)
{
	return s_entityManager._entities[id];
}

enum CameraShakeType
{
	NO_SHAKE,
	LIGHT_SHAKE,
	LIGHT_MEDIUM_SHAKE,
	MEDIUM_SHAKE,
	STRONG_SHAKE,
	MEGA_SHAKE,
};

struct Camera
{
	// 0 = will never move, 1 = exactly at target posInScreenSpace
	float followTargetRatio = 0.f;
	int32_t minX = 0;
	int32_t maxX = 0;
	Vec2 targetPosition;
	// Camera is centered on X and Y instead of top left so the zoom zooms from all sides.
	// This means that the initial posInScreenSpace is (180,90), otherwhise something at (0,0) would be on the center of the screen.
	Vec2 position = { k_baseGameWidth / 2, k_baseGameHeight / 2 };
	float zoom = 1.f;

	bool canFollowTarget = true;

	CameraShakeType cameraShakeToPerform = NO_SHAKE;
	float delayToShake = 0.f;
	float delayToShakeTimer = k_invalidTime;

	// Point where the zoom will be focused on. By default it's the center of the screen.
	Vec2 zoomFocusPoint = { k_baseGameWidth / 2, k_baseGameHeight / 2 };

	void doShake(CameraShakeType type, float delay)
	{
		cameraShakeToPerform = type;
		delayToShake = delay;
		startTimer(delayToShakeTimer);
	}
};

inline Camera s_camera;

enum LevelStages
{
    MARKETING_PHONE_STAGE,
    FIRST_DAD_PHONE_STAGE,
	GANGSTER_CONFRONTATION_STAGE,
	HUGO_INTERROGATION_STAGE,
	PHONE_CONFRONTATION_STAGE,
	FREE_STAGE,
    LEVEL_STAGES_COUNT,
};
static const char* s_levelStagesString = { "MARKETING_PHONE_STAGE\0FIRST_DAD_PHONE_STAGE\0GANGSTER_CONFRONTATION_SAGE\0HUGO_INTERROGATION_STAGE\0PHONE_CONFRONTATION_STAGE\0FREE_STAGE\0" };

struct GangsterConfrontagionStageData
{
	bool canEnterCutscene = true;
	bool canAutoMove = false;
	bool canDarwinTalk = true;
	bool hasHugoReactedToDeath = false;
	bool canOskarMockRostov = true;
	bool canHugoTalkBeforeDeath = true;
	bool canDarwinInterrupt = true;
	float fadeOutToPantryTimer = k_invalidTime;

	void reset()
	{
		canEnterCutscene = true;
		canAutoMove = false;
		canDarwinTalk = true;
		hasHugoReactedToDeath = false;
		canOskarMockRostov = true;
		canHugoTalkBeforeDeath = true;
		canDarwinInterrupt = true;
		fadeOutToPantryTimer = k_invalidTime;
	}
};

struct HugoInterrogationStageData
{
	float startDialogueTimer = 0.f;
	// If it's 3+ we can do it
	uint8_t killHugoBeforeInterrogationCounter = 0;
	bool canRostovGetNearHugo = false;
	bool canDarwinGetNearHugo = false;
	bool canWaitDuringPhoneRing = false;

	void reset()
	{
		startDialogueTimer = 0.f;
		killHugoBeforeInterrogationCounter = 0;
		canRostovGetNearHugo = false;
		canDarwinGetNearHugo = false;
		canWaitDuringPhoneRing = false;
	}
};

struct PhoneConfrontationStage
{
	bool hasStarted = false;

	void reset()
	{
		hasStarted = false;
	}
};

class Level
{
public:
	void start();
	void update();
	void imguiRender();
	void render(float renderAlpha);

private:
	LevelStages _currentLevelStage = MARKETING_PHONE_STAGE;

	GangsterConfrontagionStageData _confrontStageData;
	HugoInterrogationStageData _interrogationStageData;
	PhoneConfrontationStage _phoneStageData;

	bool _hasOpenedRestaurantDoor = false;
};

struct LevelManager
{
	inline static uint16_t s_currentLevelIndex = 0;
	inline static Level* _levels[k_maxLevels] = { new Level() };

	inline static Level* getCurrentLevel()
	{
		return _levels[s_currentLevelIndex];
	}
};

// Takes a screen position and converts it to camera/world space.
inline Vec2 convertScreenPositionToCameraSpace(Vec2 posInScreenSpace)
{
	Camera& camera = s_camera;

	if (posInScreenSpace.x > k_baseGameWidth || posInScreenSpace.y > k_baseGameHeight)
	{
		D_LOG(WARNING, "convertToCameraSpace(): Converting screen pos beyond screen bounds");
	}

	Vec2 posInCameraSpace { posInScreenSpace.x + camera.position.x, posInScreenSpace.y + camera.position.y };
	posInCameraSpace.x = posInCameraSpace.x * camera.zoom - camera.zoomFocusPoint.x;
	posInCameraSpace.y = posInCameraSpace.y * camera.zoom - camera.zoomFocusPoint.y;
	return posInCameraSpace;
}

inline float convertWorldPositionToCameraSpace(const float pos)
{
	float posInsideCamera = pos - s_camera.position.x;
	float posWithZoom = posInsideCamera * s_camera.zoom + s_camera.zoomFocusPoint.x;
	return posWithZoom;
}

inline Vec2 convertCameraSpacePositionToScreenPosition(Vec2 posInCameraSpace)
{
	Vec2 screenSpacePosition;
	screenSpacePosition.x = (posInCameraSpace.x - s_camera.position.x) / s_camera.zoom + s_camera.zoomFocusPoint.x;
	screenSpacePosition.y = (posInCameraSpace.y - s_camera.position.y) / s_camera.zoom + s_camera.zoomFocusPoint.y;
	return screenSpacePosition;
}

// Expects a worldRect with x,y in world position and w,h as the desired draw size
// Used to render sprites, since they should be drawn taking into account the camera pos and zoom
inline SDL_FRect convertWorldRectToCameraSpace(const SDL_FRect& worldRect)
{
	Camera& camera = s_camera;

	Vec2 posInCameraSpace{ worldRect.x - camera.position.x, worldRect.y - camera.position.y };
	posInCameraSpace.x = posInCameraSpace.x * camera.zoom + camera.zoomFocusPoint.x;
	posInCameraSpace.y = posInCameraSpace.y * camera.zoom + camera.zoomFocusPoint.y;

	Vec2 sizeInCameraSpace{ worldRect.w * camera.zoom, worldRect.h * camera.zoom };

	return { posInCameraSpace.x, posInCameraSpace.y, sizeInCameraSpace.x, sizeInCameraSpace.y };
}

inline bool isCharacterWaitingToDie(Entity* entity)
{
	return entity->entityState == DAMAGED_STATE && getComponentFromEntity<SpriteComponent>(*entity)->animationData.finishedPlayingAnimation;
}

inline float getLightRange(SpriteComponent* lightSprite, TransformComponent* lightTransform)
{
	float lightRange = lightSprite->getCurrentSize().x * lightTransform->scale.x;
	return lightRange;
}

inline bool isCharacterInsideLightRange(TransformComponent* characterTransform, SpriteComponent* characterSprite, TransformComponent* lightTransform, SpriteComponent* lightSprite)
{
	Vec2 characterCenterPos = { characterTransform->position.x + (characterSprite->getCurrentSize().x * 0.5f),
								characterTransform->position.y + (characterSprite->getCurrentSize().y * 0.5f) };

	float lightRange = getLightRange(lightSprite, lightTransform);
	if (characterCenterPos.x >= lightTransform->position.x && characterCenterPos.x <= lightTransform->position.x + lightRange)
	{
		return true;
	}

	return false;
}

