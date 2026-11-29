#pragma once

#include "lib.h"
#include "constants.h"
#include "SDL3/SDL_pixels.h"
#include "SDL3/SDL_rect.h"
#include <stdint.h>
#include "text.h"

class Level;
class MovementComponent;
class TransformComponent;
class AttackingComponent;
class SpriteComponent;
class RectColliderComponent;
class Entity;
class SDL_Texture;

// This needs to be the very first system to run, to ensure positions are saved for rendering interpolation
// For more information, read Gaffer Fix Your Timestep
class SavePreviousPositionSystem
{
public:
	void update();
};

class RenderingSystem
{
public:
	void createLightsBuffers();
	void createInFrontOfEverythingBuffer();
	void render(float renderAlpha);
	void renderCrosshair(float renderAlpha);

	SDL_Color _targetAmbientColor = { 255, 255, 255, 255 };
	// FColor since we use float lerping for changing the ambient color at runtime
	SDL_FColor _currentAmbientColor = { 0, 0, 0, 0 };
	// Used only for debugging with imgui
	float _debugAmbientColorPicker[4] = {255, 255, 255};

	SDL_FColor _inFrontOfEverythingColor = { 0,0,0,0 };

	void setTargetAmbientColor(uint8_t r, uint8_t g, uint8_t b)
	{
		_targetAmbientColor.r = r;
		_targetAmbientColor.g = g;
		_targetAmbientColor.b = b;
		_targetAmbientColor.a = 255;

#ifndef RELEASE_BUILD
		_debugAmbientColorPicker[0] = _targetAmbientColor.r / 255.f;
		_debugAmbientColorPicker[1] = _targetAmbientColor.g / 255.f;
		_debugAmbientColorPicker[2] = _targetAmbientColor.b / 255.f;
#endif // !RELEASE_BUILD
	}

	SDL_Texture* loadAtlas(AtlasType type);
	void reloadAtlas(AtlasType type);
private:
	SDL_Texture* getTargetLightsBuffer(LayerType layer);

	void computeLightsAtLayer(LayerType layer, bool isAffectedByAmbientLight = false);
	void renderSpritesAtLayer(LayerType layer, float renderAlpha);
	void renderLightsAtLayer(LayerType layer, bool isAffectedByAmbientLight = false);
	void renderInFrontOfEverythingTexture();

	SDL_FRect _src;
	SDL_FRect _dest;

	SDL_Texture* _loadedAtlasFiles[k_maxAtlasFiles]{ nullptr, nullptr };
	SDL_Texture* _backLightsBuffer = nullptr;
	SDL_Texture* _frontLightsBuffer = nullptr;
	SDL_Texture* _inFrontOfEverythingBuffer = nullptr;
};

class AnimationSystem
{
public:
	void update();
};

class MovementSystem
{
public:
	void update();

	// General functions
	void processHorizontalMovement(Entity* self);
	void processVerticalMovement(Entity* self);
	bool willCollideWithLevelGeometryAtPosition(Entity* self, const Vec2 positionToCheck);

	// Main character specific
	void processMainCharacterMovement();
	void handleCoyoteTime(MovementComponent* movementComponent, bool wasGrounded);
};

class DebugSystem
{
public:
	void render();
	static void debugRect(Vec2 position, RectCollider collider, SDL_Color color, bool isScreenSpaceRect = false);
	void debugLine(Vec2 start, Vec2 end, SDL_Color color);
	void debugPoint(Vec2 position, SDL_Color color);
};

struct CrossHairSmear
{
	Entity* entity = nullptr;
	Vec2 directionToMove = { 0,0 };
	float moveSpeed = 4.f;
};

class CrosshairSystem
{
public:
	void update();

	inline static float _resetSpritetimer = k_invalidTime;
	static void crosshairMeleeHitFeedback(Vec2 hitLocation);

	inline static uint8_t s_corsshairOpacity = 255;
	inline static CrossHairSmear _crosshairSmear;
};

class CombatSystem
{
public:
	void update();
	
	// Player attacks
	bool didMainCharacterTryAttackThisFrame(Entity* player, AttackingComponent* a, MovementComponent* m, SpriteComponent* s);
	void tryStartMainCharacterAttack(Entity* player, AttackingComponent* a, MovementComponent* m, TransformComponent* t, SpriteComponent* s, RectColliderComponent* c);
	void mainCharacterAttackWithWeaponInHand(Entity* player, AttackingComponent* a, MovementComponent* m, TransformComponent* t, SpriteComponent* s, RectColliderComponent* c);
	void handleMainCharacterAnimations(Entity* player, AttackingComponent* a, MovementComponent* m, SpriteComponent* s);

	// Projectiles
	void handleProjectileHitDetection(Entity* projectileEntity);
	void onProjectileCollision(Entity* projectileEntity, bool applyShake);

	// Cleared at the beginning of each frame
	// This is the only place where we use RectCollider.topLeftPointOffset as a world position
	inline static RectCollider s_attackCollisionsToDebugThisFrame[10];

	void addColliderToDebugList(Vec2 position, RectCollider collider)
	{
#ifndef RELEASE_BUILD
		for (RectCollider& col : s_attackCollisionsToDebugThisFrame)
		{
			if (!col.isValidCollider())
			{
				Vec2 colliderStartingPosition = getColliderPosition(position, collider);
				col.topLeftPointOffset = { (int32_t)colliderStartingPosition.x, (int32_t)colliderStartingPosition.y };
				col.size = collider.size;
				return;
			}
		}

		D_LOG(ERROR, "addColliderToDebugList(): Colliders to debug is full, can't debug more");

#endif // !RELEASE_BUILD
	}

	void clearDebugCollisions()
	{
		for (RectCollider& col : s_attackCollisionsToDebugThisFrame)
		{
			col.invalidate();
		}
	}
};

class UISystem
{
public:
	void start();
	void update();
	void render(RenderingSystem* renderingSystem);
	void debugColliders();

	enum DialgueSpriteType
	{
		DIALOGUE_BASE_SPRITE,
		DIALOGUE_INDICATOR_SPRITE,
		DIALOGUE_INDICATOR_OUTLINE_SPRITE,
		DIALOGUE_FINISHED_INDICATOR_SPRITE,
		DIALOGUE_OPTION_BORDER_SPRITE,
		DIALOGUE_OPTION_HOVERED_BORDER_SPRITE,
		DIALOGUE_TENSION_FADE_SPRITE,
		// Tension portraits
		DIALOGUE_ROSTOV_FACE_SPRITE,
		DIALOGUE_UNKNOWN_FACE_SPRITE,
		DIALOGUE_PA_FACE_SPRITE,
		DIALOGUE_OSKAR_FACE_SPRITE,
		DIALOGUE_HUGO_FACE_SPRITE,
		DIALOGUE_SPRITE_COUNT
	};

	struct DialogueCharacter
	{
		IVec2 atlasOffset{ 0,0 };
		Vec2 size{ 0.f, 0.f };
		Vec2 startingPosition{ 0.f, 0.f };
		float secondsToStartShowingCharacter = 0.f;
		SDL_Color overrideColor = { 0, 0, 0, 0 };
		TextEffectType textEffectToApply = INVALID_EFFECT;

		// Changed at runtime if needed
		Vec2 position{ 0.f, 0.f };
		float opacity = 0.f;
		float dynamicYSize = 0.f;
		Vec2 velocity = { 0.f, 0.f };
		float timeSinceCharacterAppeared = 0.f;
		// Used to run code only once per character
		bool wasInitialized = false;
		float angularVelocity = 0.f;
		float rotationAngle = 0.f;
		// Used by some events to do things at specific times (ex swap a-A h-H for laugh every x seconds)
		float periodEffectTimer = 0.f;

		bool isValid()
		{
			return size.x > 0.f;
		}

		void reset()
		{
			this->atlasOffset = { 0,0 };
			this->startingPosition = { 0.f, 0.f };
			this->position = { 0.f, 0.f };
			this->size = { 0.f, 0.f };
			this->secondsToStartShowingCharacter = 0.f;
			this->opacity = 0.f;
			this->dynamicYSize = 0.f;
			this->velocity = { 0.f, 0.f };
			this->overrideColor = { 0, 0,0 };
			this->timeSinceCharacterAppeared = 0.f;
			this->textEffectToApply = INVALID_EFFECT;
			this->wasInitialized = false;
			this->rotationAngle = 0.f;
			this->angularVelocity = 0.f;
			this->periodEffectTimer = 0.f;
		}
	};

	enum DialogueOptionState
	{
		DIALOGUE_OPTION_IDLE_STATE,
		DIALOGUE_OPTION_HOVERED_STATE,
		DIALOGUE_OPTION_CHOSEN_STATE,
		DIALOGUE_OPTION_NOT_CHOSEN_STATE
	};

	struct DialogueOption
	{
		DialogueCharacter characters[k_maxCharactersPerDialogue];
		DialogueOptionState state = DIALOGUE_OPTION_IDLE_STATE;
		TextType dialogueType = INVALID_TEXT;
		int8_t tensionDelta = 0;
		TextTensionType optionTensionType = NORMAL_TENSION;

		// Used to know x,y,w,h for collisions
		SDL_FRect colliderDest{};

		// Changed at runtime
		Vec2 dialogueBoxSize{ 0.f, 0.f };
		float fadeOutTimer = 0.f;
		float dialogueBoxDynamicYSize = 0.f;
		float secondsToStartShowingOption = 0.f;
		// Used to fade out when another option is selected. 
		// This controls the opacity of everything rendered for a dialogue option (text + sprites)
		float opacity = 255.f;
		// Color of the square background that surrounds characters
		SDL_Color backgroundSpriteColor{ 0, 0, 0, 0};
		// Color of the hovered sprite
		SDL_Color hoveredBorderSpriteColor{ 0, 0, 0, 0 };

		bool isMidSentenceInterruption = false;

		void destroyDialogueOption()
		{
			for (uint16_t i = 0; i < k_maxCharactersPerDialogue; ++i)
			{
				if (!characters[i].isValid())
				{
					break;
				}

				this->characters[i].reset();
			}

			this->dialogueBoxSize = {0.f, 0.f};
			this->colliderDest.x = this->colliderDest.y = this->colliderDest.w = this->colliderDest.h = 0.f;
			this->dialogueType = INVALID_TEXT;
			this->state = DIALOGUE_OPTION_IDLE_STATE;
			this->opacity = 255.f;
			this->backgroundSpriteColor = { 0, 0, 0, 0 };
			this->hoveredBorderSpriteColor = { 0, 0, 0, 0};
			this->fadeOutTimer = 0.f;
			this->dialogueBoxDynamicYSize = 0.f;
			this->secondsToStartShowingOption = 0.f;
			this->tensionDelta = 0;
			this->optionTensionType = NORMAL_TENSION;
			this->isMidSentenceInterruption = false;
		}

		bool isValid()
		{
			return characters[0].isValid();
		}
	};

	enum DialogueStateType
	{
		DIALOGUE_BASE_STATE, // Base state unless it's changed for one of the below
		DIALOGUE_ENDED_STATE, // Set automatically when a dialogue finishes or we choose an option. It starts animating back. Being in this state does not mean  it's invisible
		DIALOGUE_INTERRUPTED_STATE, // Set manually. Explodes all characters.
		DIALOGUE_FINISHED_INTERRUPTED, // Set automatically when all characters from the interruption are off screen. Moves automatically to ended state when all are off screen + fade out ended.
	};

	struct EffectWithParamaters
	{
		TextEffectType effect = INVALID_EFFECT;
		float effectArgument = k_invalidId;
		float secondsToApplyEffectAfterDialogueStarted = k_invalidTime;

		bool isValid()
		{
			return effect != INVALID_EFFECT;
		}

		void reset()
		{
			effect = INVALID_EFFECT;
			effectArgument = k_invalidId;
			secondsToApplyEffectAfterDialogueStarted = k_invalidTime;
		}
	};

	struct Dialogue
	{
		DialogueCharacter characters[k_maxCharactersPerDialogue];
		uint8_t tensionDelta = 0;

		// Changed at runtime
		TextType dialogueType = INVALID_TEXT;
		DialogueStateType state = DIALOGUE_BASE_STATE;
		bool isScreenSpace = false;
		float timeSinceDialogueStarted = 0.f;
		float timeSinceFinalCharacterWasDrawn = 0.f;
		Vec2 dialogueBoxSize{ 0.f, 0.f };
		Vec2 topLeftPosition{ 0.f,0.f };
		DialogueAlignmentType alignmentType = DIALOGUE_CENTER_ALIGNED;
		// Used to animate the dialogue box from left to right
		float dialogueBoxDynamicXSize = 0.f;
		float speechIndicatorDynamicYSize = 0.f;
		// Only matters if the current dialogue has options.
		// Only set when all animations end, not exactly when the option is selected
		TextType dialogueOptionChosen = INVALID_TEXT;
		TextType dialogueOptionHovered = INVALID_TEXT;
		Entity* entityTalking = nullptr;
		float dialogueOutlineDynamicXSize = 0.f;
		// This is what we use to know the exact frame an option was chosen
		TextType dialogueOptionPressedThisFrame = INVALID_TEXT;
		// Used since text effects that cause a camera shake should only shake once on startup. Not once per character
		bool hasAppliedShakeForCurrentWord = false;
		float secondsToAutoSkipDialogue = 1.f;

		// Don't use directly, call destroyCurrentDialogue() instead
		void destroyDialoge()
		{
			for (uint16_t i = 0; i < k_maxCharactersPerDialogue; ++i)
			{
				if (!characters[i].isValid())
				{
					break;
				}

				this->characters[i].reset();
			}

			this->state = DIALOGUE_BASE_STATE;
			this->timeSinceDialogueStarted = 0.f;
			this->timeSinceFinalCharacterWasDrawn = 0.f;
			this->dialogueBoxSize = { 0.f, 0.f };
			this->isScreenSpace = false;
			this->alignmentType = DIALOGUE_CENTER_ALIGNED;
			this->dialogueBoxDynamicXSize = 0.f;
			this->dialogueType = INVALID_TEXT;
			this->dialogueOptionChosen = INVALID_TEXT;
			this->dialogueOptionHovered = INVALID_TEXT;
			this->tensionDelta = 0;
			this->entityTalking = nullptr;
			this->speechIndicatorDynamicYSize = 0.f;
			this->dialogueOutlineDynamicXSize = 0.f;
			this->hasAppliedShakeForCurrentWord = false;
			this->secondsToAutoSkipDialogue = 1.f;
			this->dialogueOptionPressedThisFrame = INVALID_TEXT;
		}
	};

	struct DialogueOptionsDTO
	{
		TextType options[k_maxDialogueOptions];

		DialogueOptionsDTO(TextType opt1 = INVALID_TEXT, TextType opt2 = INVALID_TEXT, TextType opt3 = INVALID_TEXT)
		{
			options[0] = opt1;
			options[1] = opt2;
			options[2] = opt3;
		}
	};

	// Used when we want to delay playing a dialogue for x seconds
	struct DelayedDialogueData
	{
		DialogueOptionsDTO options;
		TextType text = INVALID_TEXT;
		float secondsToPlayDialogue = k_invalidTime;
		float secondsToPlayDialogueTimer = k_invalidTime;

		bool isValid()
		{
			return text != INVALID_TEXT;
		}

		void invalidateTimer()
		{
			secondsToPlayDialogue = k_invalidTime;
			secondsToPlayDialogueTimer = k_invalidTime;
		}

		void invalidateData()
		{
			text = INVALID_TEXT;
			options = DialogueOptionsDTO();
		}
	};

	void pushEntityDialogue(TextType dialogueTextType, const DialogueOptionsDTO dialogueOptions = {},
					  bool isScreenSpace = false, Vec2 screenSpacePosition = {0.f, 0.f}, DialogueAlignmentType alignmentType = DIALOGUE_CENTER_ALIGNED);
	void pushCellphoneDialogue(TextType dialogueTextType, const DialogueOptionsDTO dialogueOptions = {});
	void receivePhoneCallAndPushDialogueOnAnswer(UISystem::DialgueSpriteType tensionFaceSprite, TextType dialogueTextType, const DialogueOptionsDTO dialogueOptions = {});

	bool isCurrentDialogue(TextType dialogueType);
	bool isDialogueBeingInterrupted(TextType dialogueType);
	bool hasDialogueFinihsed(TextType dialogueType);
	bool hasInterruptedMidSentence(TextType interruptionTextType);
	bool hasChosenOption(TextType dialogueType);
	bool hasDialogueFinishedInterrupting(TextType dialogueType);
	bool hasAnyDialogueOngoing();
	bool doesCurrentDialogueHaveMidSentenceInterruption();
	bool canInterruptDialogue(TextType dialogueType);
	bool canInterruptCurrentDialogue();
	bool didChooseDialogueOptionThisFrame(TextType dialogueType);
	bool isDialogueOptionVisibleAtIndex(uint8_t index);

	void skipDialogue();
	// If true it also triggers a screen shake. Player screen shake is done dependent on the dialogue choices
	void interruptCurrentDialogue(bool wasInterruptionDoneByNPC = false);
	void destroyCurrentDialogue();

	// Array index is the decimal ASCII of the character and the value is index on font atlas.
	// For example asciiToAtlasIndex[97] = 1 means that lower case 'a' (dec 97 asciiToAtlasIndex) is on index 1 of the font atlas.
	uint16_t _asciiToAtlasIndex[k_maxFontGlyphs]{ 0 };

	//TODO: Improve later
	Dialogue _currentDialogue;
	DialogueOption _dialogueOptions[k_maxDialogueOptions];

	bool isDialogueDelayed(TextType dialogueType);
	void delayNextDialogueFor(float seconds);
	DelayedDialogueData _delayedDialogueData;

	TextType _lastDialogueType = INVALID_TEXT;
	TextType _lastOptionChosen = INVALID_TEXT;

	enum CellphoneState
	{
		CELLPHONE_NOT_VISIBLE_STATE,
		CELLPHONE_PENDING_CALL_STATE,
		CELLPHONE_TALKING
	};

	struct Cellphone
	{
		Entity* entity = nullptr;
		CellphoneState state = CELLPHONE_NOT_VISIBLE_STATE;
		TextType textToShowOnAnswer = INVALID_TEXT;
		DialogueOptionsDTO dialogueOptionsToShowOnAnswer{ INVALID_TEXT , INVALID_TEXT , INVALID_TEXT };
		UISystem::DialgueSpriteType tensionFaceSprite = DIALOGUE_BASE_SPRITE;
	};

	void hangupPhone();

	Cellphone _cellphone;

	EffectWithParamaters _effectsWithParamatersToApply;

	// Tension
	bool _isTensionBarVisible = false;

	uint8_t _playerTension = 0;
	float _playerTensionSpriteXSize = 0.f;

	uint8_t _enemyTension = 0;
	float _enemyTensionSpriteXSize = 0.f;
	DialgueSpriteType _enemyTensionFaceSprite = DIALOGUE_UNKNOWN_FACE_SPRITE;

	void pushTensionBar(DialgueSpriteType enemyTensionFaceSprite) { _isTensionBarVisible = true; _enemyTensionFaceSprite = enemyTensionFaceSprite; _enemyTension = 0; }
	void popTensionBar() { _isTensionBarVisible = false; }
};