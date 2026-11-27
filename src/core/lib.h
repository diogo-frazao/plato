#pragma once

#include <stdint.h>
#include <cmath>
#include "log.h"

#pragma region Entity States

enum EntityState
{
	NO_STATE,

	// Locomotion. Controller by Movement System. Some are only used by rostov, not by npcs
	IDLE_STATE,
	WALK_STATE, // Used during cutscenes
	TAKE_OFF_STATE,
	RUNNING_STATE,
	SLOWDOWN_STATE,
	JUMPING_STATE,
	FALLING_STATE,
	ROLLING_STATE,

	//General
	ON_CUTSCENE_STATE,

	// Combat. Controlled by Combat System
	ATTACKING_STATE,
	DAMAGED_STATE,
	WAITING_TO_DIE_STATE,
	DEAD_STATE,
};

enum EntityType
{
	DEFAULT_ENTITY_TYPE,
	ROSTOV_ENTITY,
	DARWIN_ENTITY,
	OSKAR_ENTITY,
	HUGO_ENTITY,
};

inline const char* getEntityTypeAsString(EntityType type)
{
	switch (type)
	{
	case DEFAULT_ENTITY_TYPE:
		return "DEFAULT_ENTITY_TYPE";
	case ROSTOV_ENTITY:
		return "ROSTOV_ENTITY";
	case DARWIN_ENTITY:
		return "DARWIN_ENTITY";
	case OSKAR_ENTITY:
		return "OSKAR_ENTITY";
	case HUGO_ENTITY:
		return "HUGO_ENTITY";
	}

	return "NOT SUPPORTED";
}

inline bool isEntityInCombatState(EntityState state)
{
	return state == ATTACKING_STATE || state == DAMAGED_STATE || state == WAITING_TO_DIE_STATE || state == DEAD_STATE;
}

inline bool isEntityAlreadyDying(EntityState state)
{
	return state == DEAD_STATE;
}

inline bool canPlayerSkipDialogues(EntityState state)
{
	return state == ON_CUTSCENE_STATE;
}

inline bool canKillyEntityFromCurrentState(EntityState state)
{
	return state == WAITING_TO_DIE_STATE;
}

inline const char* getEntityStateAsString(EntityState state)
{
	switch (state)
	{
	case IDLE_STATE:
		return "Idle";
	case TAKE_OFF_STATE:
		return "Takeoff";
	case RUNNING_STATE:
		return "Running";
	case SLOWDOWN_STATE:
		return "Slowdown";
	case JUMPING_STATE:
		return "Jumping";
	case FALLING_STATE:
		return "Falling";
	case ATTACKING_STATE:
		return "Attacking";
	case ON_CUTSCENE_STATE:
		return "On cutscene";
	case DAMAGED_STATE:
		return "Damaged";
	case WAITING_TO_DIE_STATE:
		return "Waiting to Die";
	case DEAD_STATE:
		return "Dead";
	}

	return "INVALID";
}

#pragma endregion

enum SpriteType
{
	INVALID_SPRITE,
	MANUAL_SPRITE,
	TODO_REMOVE_BG_SPRITE,
	TODO_REMOVE_FG_SPRITE,

	WHITE_ONE_BY_ONE_SPRITE,

	//Lights
	ROUND_LIGHT_SPRITE,
	STREET_LAMP_LIGHT_SPRITE,
	BIG_ROUND_LIGHT_SPRITE,
	ROUND_LOW_QUALITY_LIGHT_SPRITE,
	LONG_THIN_LIGHT_SPRITE,

	TODO_REMOVE_LEVEL_GEOMETRY_SPRITE,
	TODO_TEMOVE_INVISIBLE_SPRITE,
	TODO_REMOVE_RESTAURANT_INTERIOR,
	TODO_REMOVE_RESTAURANT_FLOOR_SPRITE,

	// FG
	RESTAURANT_BAKED_HIGHLIGHTS_SPRITE,
	RESTAURANT_TABLE_FG_SPRITE,
	PANTRY_TABLE_SPRITE,
	PANTRY_CHAIR_SPRITE,
	RESTAURANT_CHAIR_SPRITE,

	// Weapons
	GOLF_WEAPON_SPRITE,
	THROWABLE_BOTTLE_SPRITE,

	// Main Character
	CHARACTER_IDLE_SPRITE,
	CHARACTER_WALK_SPRITE,
	CHARACTER_TAKEOFF_SPRITE,
	CHARACTER_RUN_SPRITE,
	CHARACTER_JUMP_SPRITE,
	CHARACTER_ROLL_GUN_SPRITE,
	CHARACTER_FALL_SPRITE,
	CHARACTER_DAMAGED_SPRITE,

	// Main Character Limping
	CHARACTER_WEAPON_PISTOL_IDLE_LIMP_SPRITE,
	CHARACTER_WEAPON_PISTOL_TAKEOFF_LIMP_SPRITE,
	CHARACTER_WEAPON_PISTOL_RUN_LIMP_SPRITE,

	// Main Character pistol
	CHARACTER_WEAPON_PISTOL_IDLE_SPRITE,
	CHARACTER_WEAPON_PISTOL_TAKEOFF_SPRITE,
	CHARACTER_WEAPON_PISTOL_RUN_SPRITE,
	CHARACTER_WEAPON_PISTOL_FIRE_SPRITE,

	// Character FX
	CHARACTER_WEAPON_PISTOL_FX_SPRITE,

	// Bullets
	PISTOL_BULLET_SPRITE,

	// Main Character Golf weapon
	CHARACTER_WEAPON_GOLF_IDLE_SPRITE,
	CHARACTER_WEAPON_GOLF_TAKEOFF_SPRITE,
	CHARACTER_WEAPON_GOLF_RUN_SPRITE,
	CHARACTER_WEAPON_GOLF_SLOWDOWN_SPRITE,
	CHARACTER_WEAPON_GOLF_JUMP_SPRITE,
	CHARACTER_WEAPON_GOLF_FALL_SPRITE,

	// Main Character Golf weapon attacks
	CHARACTER_WEAPON_GOLF_ATTACK_MIDDLE_SPRITE,

	// Oskar
	OSKAR_IDLE_SPRITE,
	OSKAR_RUN_SPRITE,
	OSKAR_ATTACK_SPRITE,
	OSKAR_SHOT_FALL_SPRITE,
	OSKAR_SHOT_RECOVER_SPRITE,
	OSKAR_FALL_DEATH_SPRITE,

	// Hugo
	HUGO_IDLE_SPRITE,
	HUGO_IDLE_BOTTLE_SPRITE,
	HUGO_RUN_SPRITE,
	HUGO_RUN_BOTTLE_SPRITE,
	HUGO_THROW_BOTTLE_SPRITE,
	HUGO_PUNCH_SPRITE,
	HUGO_SHOT_FALL_SPRITE,

	// Darwin
	DARWIN_PLACEHOLDER_SPRITE,

	CELLPHONE_IDLE_SPRITE,

	// Crosshairs
	CROSSHAIR_MELEE_WEAPON_SPRITE,
	CROSSHAIR_MELEE_WEAPON_HIT_SPRITE,

	//FX
	SMEAR_MELEE_ATTACK_SPRITE,
	TURN_PARTICLE_SPRITE,
	DAKEN_ROOMS_SHADOW_SPRITE,
	TAKEOFF_PARTICLE_SPRITE
};
static const char* s_allSpritesAsString = "INVALID_SPRITE\0TODO_REMOVE_BG_SPRITE\0TODO_REMOVE_FG_SPRITE\0WHITE_ONE_BY_ONE_SPRITE\0ROUND_LIGHT_SPRITE\0STREET_LAMP_LIGHT_SPRITE\0BIG_ROUND_LIGHT_SPRITE\0ROUND_LOW_QUALITY_LIGHT_SPRITE\0LONG_THIN_LIGHT_SPRITE\0TODO_REMOVE_LEVEL_GEOMETRY_SPRITE\0TODO_TEMOVE_INVISIBLE_SPRITE\0TODO_REMOVE_RESTAURANT_INTERIOR\0TODO_REMOVE_RESTAURANT_FLOOR_SPRITE\0GOLF_WEAPON_SPRITE\0CHARACTER_IDLE_SPRITE\0CHARACTER_TAKEOFF_SPRITE\0CHARACTER_RUN_SPRITE\0CHARACTER_JUMP_SPRITE\0CHARACTER_FALL_SPRITE\0CHARACTER_WEAPON_GOLF_IDLE_SPRITE\0CHARACTER_WEAPON_GOLF_TAKEOFF_SPRITE\0CHARACTER_WEAPON_GOLF_RUN_SPRITE\0CHARACTER_WEAPON_GOLF_SLOWDOWN_SPRITE\0CHARACTER_WEAPON_GOLF_JUMP_SPRITE\0CHARACTER_WEAPON_GOLF_FALL_SPRITE\0CHARACTER_WEAPON_GOLF_ATTACK_MIDDLE_SPRITE\0OSKAR_IDLE_SPRITE\0GANGSTER_SMALL_HURT_BOTTOM_SPRITE\0GANGSTER_SMALL_HURT_BOTTOM_RECOVER_SPRITE\0GANGSTER_SMALL_HURT_BOTTOM_BOTTOM_SPRITE\0GANGSTER_SMALL_HURT_BOTTOM_BOTTOM_RECOVER_SPRITE\0GANGSTER_SMALL_HURT_BOTTOM_TOP_SPRITE\0GANGSTER_SMALL_HURT_BOTTOM_TOP_RECOVER_SPRITE\0GANGSTER_SMALL_HURT_TOP_SPRITE\0GANGSTER_SMALL_HURT_TOP_RECOVER_SPRITE\0GANGSTER_SMALL_HURT_TOP_BOTTOM_SPRITE\0GANGSTER_SMALL_HURT_TOP_BOTTOM_RECOVER_SPRITE\0GANGSTER_SMALL_HURT_TOP_TOP_SPRITE\0GANGSTER_SMALL_HURT_TOP_TOP_RECOVER_SPRITE\0GANGSTER_SMALL_CRAWL_SPRITE\0GANGSTER_SMALL_WAIT_TO_DIE_SPRITE\0GANGSTER_SMALL_DEAD_SPRITE\0GANGSTER_HUGO_SPRITE\0GANGSTER_OSKAR_SPRITE\0DARWIN_PLACEHOLDER_SPRITE\0CELLPHONE_IDLE_SPRITE\0CROSSHAIR_MELEE_WEAPON_SPRITE\0CROSSHAIR_MELEE_WEAPON_HIT_SPRITE\0SMEAR_MELEE_ATTACK_SPRITE\0TURN_PARTICLE_SPRITE\0TAKEOFF_PARTICLE_SPRITE\0";

enum RotationPivot
{
	DEFAULT_CENTER_ROTATION,
	TOP_LEFT_ROTATION
};

enum ScaleXPivot
{
	CENTER_X_SCALE_PIVOT,
	LEFT_X_SCALE_PIVOT,
	RIGHT_X_SCALE_PIVOT
};

// To recall how the lighting/layers pipeline works, check RenderingSystem::render
enum LayerType
{
	BEHIND_LIGHTS_LAYER,		// Affected directly by ambient light
	BACK_LIGHTS_LAYER,			// Can be used for circle shine that follows rostov
								// ^ Ambient light applied, above affected, below not
	BAKED_HIGHLIGHTS_LAYER,		// Not affected by ambient light
	CHARACTERS_LAYER,			// Applies the ambient light by darkening the color of the sprites
	FRONT_LIGHTS_LAYER,			// Where the scene lights are. Sprites with additive blend mode
								// ^ Scene lights applied, above affected, below not 
	LEVEL_GEOMETRY_LAYER,		// Used for floors and level geometry
	DARKEN_ROOMS_LAYER,			// Used to hide certain rooms by shadows until we open the door
	UI_LAYER,					// Used for UI, FX
	CROSSHAIR_LAYER,			// Deprectated.
};

static const char* s_allLayersAsString = { "BEHIND_LIGHTS_LAYER\0BACK_LIGHTS_LAYER\0BAKED_HIGHLIGHTS_LAYER\0FOREGROUND_LAYER\0CHARACTERS_LAYER\0FRONT_LIGHTS_LAYER\0LEVEL_GEOMETRY_LAYER\0DARKEN_ROOMS_LAYER\0UI_LAYER\0CROSSHAIR_LAYER\0" };

enum AtlasType
{
	GAME_ATLAS,
	LIGHTS_ATLAS,
	FONT_ATLAS
};

struct IVec2
{
	IVec2() = default;
	IVec2(int32_t x, int32_t y) : x(x), y(y) {};

	int32_t x;
	int32_t y;
};

struct Vec2
{
	Vec2() = default;
	Vec2(float x, float y) : x(x), y(y) {}

	float x;
	float y;
};

struct RectCollider
{
	RectCollider() = default;
	RectCollider(const IVec2 topLeftOffset, const IVec2 size) : topLeftPointOffset(topLeftOffset), size(size) {};

	bool isValidCollider() { return size.x > 0.f && size.y > 0.f; }
	void invalidate() { topLeftPointOffset.x = 0; topLeftPointOffset.y = 0; size.x = 0; size.y = 0; }

	IVec2 topLeftPointOffset{ 0,0 };
	IVec2 size{ 0,0 };
};

// In degrees
inline float getAngleBetweenTwoPoints(Vec2 a, Vec2 b)
{
	static constexpr float PI = 3.1415f;

	float deltaY = b.y - a.y;
	float deltaX = b.x - a.x;

	float angleInRadians = atan2(deltaY, deltaX);
	return angleInRadians * 180 / PI;
}

inline bool isTimerOngoing(float timer)
{
	return timer >= 0.f;
}

inline void startTimer(float& timer)
{
	timer = 0.f;
}

inline void invalidateTimer(float& timer)
{
	timer = -1;
}

inline float randomFloatZeroToOne()
{
	// 0-9
	int r = rand() % 10;
	float final = (float)r / (float)10;
	return final;
}

inline int randomRange(int maxInclusive)
{
	return rand() % maxInclusive + 1;
}

inline float clamp(float value, float min, float max)
{
	if (value < min)
	{
		return min;
	}

	if (value > max)
	{
		return max;
	}

	return value;
}

inline int32_t min(int32_t a, int32_t b)
{
	if (a > b)
	{
		return b;
	}

	return a;
}

inline uint64_t min(uint64_t value, uint64_t max)
{
	if (value > max)
	{
		return max;
	}

	return value;
}

inline float mapRange(float value, float inputMin, float inputMax, float outMin, float outMax)
{
	return outMin + (value - inputMin) * (outMax - outMin) / (inputMax - inputMin);
}

inline float lerp(float a, float b, float time)
{
	return a + (b - a) * time;
}

inline Vec2 lerp(Vec2 a, Vec2 b, float time)
{
	return Vec2(lerp(a.x, b.x, time), lerp(a.y, b.y, time));
}

inline Vec2 getColliderPosition(const Vec2 position, const RectCollider collider)
{
	return { position.x + collider.topLeftPointOffset.x, position.y + collider.topLeftPointOffset.y };
}

inline float max(float a, float b)
{
	if (a > b)
	{
		return a;
	}

	return b;
}

inline float min(float a, float b)
{
	if (a < b)
	{
		return a;
	}

	return b;
}

inline float approach(float current, float target, float increase)
{
	if (current < target)
	{
		return min(current + increase, target);
	}

	return max(current - increase, target);
}

inline float sign(float x)
{
	return (x >= 0) ? 1 : -1;
}

inline int8_t sign(int32_t amount)
{
	return (amount >= 0) ? 1 : -1;
}

inline bool aabb(Vec2 positionA, Vec2 positionB, const RectCollider a, const RectCollider b)
{
	Vec2 aTopLeftWithOffset = getColliderPosition(positionA, a);
	Vec2 bTopLeftWithOffset = getColliderPosition(positionB, b);

	return aTopLeftWithOffset.x < bTopLeftWithOffset.x + b.size.x &&	// Collision on Left of a and right of b
		aTopLeftWithOffset.x + a.size.x > bTopLeftWithOffset.x &&		// Collision on Right of a and left of b
		aTopLeftWithOffset.y < bTopLeftWithOffset.y + b.size.y &&		// Collision on Top of a and Bottom of b
		aTopLeftWithOffset.y + a.size.y > bTopLeftWithOffset.y;			// Collision on Bottom of a and Top of b
}