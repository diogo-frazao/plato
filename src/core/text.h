#pragma once

#include <stdint.h>
#include "constants.h"
#include "lib.h"
#include <SDL3/SDL_pixels.h>

enum TextType
{
	INVALID_TEXT,
	DEBUG_TEXT,
	ETC_TEXT,
	// Marketing dialogue
	MARKETING_PHONE_1,
	MARKETING_PHONE_2,
	MARKETING_PHONE_2_A,
	MARKETING_PHONE_2_A_1,
	MARKETING_PHONE_2_B,
	MARKETING_PHONE_2_B_1,
	MARKETING_PHONE_2_B_2,
	MARKETING_PHONE_3,
	MARKETING_PHONE_3_C_1,
	MARKETING_PHONE_3_C_2,
	MARKETING_PHONE_3_C_3,
	MARKETING_PHONE_3_C_3_I,
	MARKETING_PHONE_3_C_4,
	MARKETING_PHONE_3_C_4_I,
	MARKETING_PHONE_3_C_5,
	MARKETING_PHONE_3_C_5_A,
	MARKETING_PHONE_3_C_5_B,
	MARKETING_PHONE_3_A,
	MARKETING_PHONE_3_A_1,
	MARKETING_PHONE_3_B,
	MARKETING_PHONE_3_B_1,
	MARKETING_PHONE_3_B_2,
	MARKETING_PHONE_3_C,
	MARKETING_PHONE_4,
	MARKETING_PHONE_5,
	MARKETING_PHONE_6,
	MARKETING_PHONE_6_I,
	MARKETING_PHONE_6_I_1,
	MARKETING_PHONE_7,
	MARKETING_PHONE_7_A,
	MARKETING_PHONE_7_A_1,
	MARKETING_PHONE_7_B,
	MARKETING_PHONE_7_C,
	MARKETING_PHONE_8,
	MARKETING_PHONE_8_I,
	MARKETING_PHONE_9,
	MARKETING_PHONE_9_I,
	MARKETING_PHONE_10,
	MARKETING_PHONE_10_A,
	MARKETING_PHONE_10_B,
	// Starting dialogue with dad
	ONE_DAD_PHONE_1,
	ONE_DAD_PHONE_1_I,
	ONE_DAD_PHONE_1_I_1,
	ONE_DAD_PHONE_1_I_1_A,
	ONE_DAD_PHONE_1_I_1_B,
	ONE_DAD_PHONE_1_I_2,
	ONE_DAD_PHONE_1_I_2_A,
	ONE_DAD_PHONE_1_I_2_B,
	ONE_DAD_PHONE_1_I_3,
	ONE_DAD_PHONE_1_I_4,
	ONE_DAD_PHONE_1_I_4_A,
	ONE_DAD_PHONE_1_I_4_B,
	ONE_DAD_PHONE_1_I_5,
	ONE_DAD_PHONE_2,
	ONE_DAD_PHONE_2_A,
	ONE_DAD_PHONE_2_B,
	ONE_DAD_PHONE_3,
	ONE_DAD_PHONE_3_A,
	ONE_DAD_PHONE_3_B,
	ONE_DAD_PHONE_3_C,
	ONE_DAD_PHONE_4,
	ONE_DAD_PHONE_5,
	ONE_DAD_PHONE_5_A,
	ONE_DAD_PHONE_5_B,
	ONE_DAD_PHONE_6,
	ONE_DAD_PHONE_7,
	ONE_DAD_PHONE_8,
	ONE_DAD_PHONE_9,
	ONE_DAD_PHONE_10,
	ONE_DAD_PHONE_10_I,
	ONE_DAD_PHONE_11,
	ONE_DAD_PHONE_11_A,
	ONE_DAD_PHONE_11_B,
	ONE_DAD_PHONE_12,
	// Gangster confrontation
	C_1,
	C_1_I,
	C_1_I_1,
	C_1_I_1_I,
	C_1_I_2,
	C_2,
	C_2_A,
	C_2_A_1,
	C_2_B,
	C_2_B_1,
	C_2_C,
	C_3,
	C_3_1,
	C_3_1_A,
	C_3_1_B,
	C_3_1_C,
	C_4,
	C_4_1,
	C_4_1_I,
	C_4_2,
	C_4_3,
	C_4_3_I,
	C_AIM_1,
	C_AIM_2,
	C_ROSTOV_HURT,
	C_SHOOT_1,
	C_SHOOT_2,
	C_DARWIN_BEG,
	C_SHOOT_3,
	C_SHOOT_3_A,
	C_SHOOT_3_B,
	// Hugo interrogation
	I_1,
	I_2,
	I_3,
	I_4,
	I_5,
	I_6,
	I_7,
	I_8,
	I_8_A,
	I_8_B,
	I_8_C,
	I_9,
	I_9_I,
	I_10,
	I_11,
	I_12,
	I_12_A,
	I_12_B,
	I_13,
	I_13_A,
	I_13_A_1,
	I_13_B_LOW_TENSION,
	I_13_B_LOW_TENSION_1,
	I_13_B_LOW_TENSION_2,
	I_13_B_HIGH_TENSION,
	I_Q_A,
	I_Q_B,
	I_Q_C,
	I_14,
	I_15,
	I_15_A,
	I_15_A_1,
	I_15_B,
	I_15_B_1,
	I_16,
	I_16_I,
	I_16_I_1,
	I_16_NOT_I,
	I_17,
	I_17_I,
	I_18,
	I_18_I,
	I_19,
	I_20,
	I_21,
	I_22,
	I_22_A,
	I_22_B,
	I_22_B_1,
	I_22_B_1_A,
	I_22_B_1_B,
	// Interrogation phone call
	IC_1,
	IC_2,
	IC_3,
	IC_3_A,
	IC_3_B,
	IC_4,
	IC_5,
	IC_6,
	IC_6_A,
	IC_6_A_1,
	IC_6_A_2,
	IC_6_B,
	IC_6_C,
	IC_6_C_1,
	IC_6_BC_1,
	IC_6_BC_2,
	IC_7,
	IC_8,
	IC_8_A,
	IC_8_A_1,
	IC_8_B,
	IC_8_B_1,
	IC_9,
	IC_9_A,
	IC_9_B,
	IC_10,
	IC_11,
	IC_12,
	IC_13,
	IC_14,
	IC_15,
	IC_15_I,
	IC_16,
	IC_17,
	IC_17_I,
	IC_18,
	IC_19,
	IC_19_I,
	IC_20,
	AC_1,
	AC_2,
	AC_2_A,
	AC_2_B,
	AC_2_C,
	AC_2_A_SMASH,
	AC_2_B_SMASH,
	AC_3,
	AC_4,
	AC_5,
	AC_6,
	AC_7,
	AC_7_A,
	AC_7_B,
	AC_8,
	AC_9,
	AC_KILL_1,
	AC_KILL_2,
	D_1,
	D_2,
	D_3,
	D_4,
	D_5,
	D_6,
	D_7,
	D_8,
	D_9,
	D_10,
	D_11,
	D_12,
	D_12_A,
	D_12_A_1,
	D_12_A_2,
	D_12_A_2_A,
	D_12_A_2_B,
	D_12_B,
	D_12_B_1,
	D_12_B_2,
	D_12_B_2_A,
	D_12_B_2_B,
	D_13_LOW_TENSION,
	D_13_HIGH_TENSION,
	D_14,
	E_1,
	E_2,
	E_3,
	E_4,
	E_5,
	E_6,
	E_7,
	E_7_A,
	E_7_A_1,
	E_7_A_2,
	E_7_A_2_A,
	E_7_A_2_A_1,
	E_7_A_2_A_2,
	E_7_A_2_A_3,
	E_7_A_2_A_3_A,
	E_7_A_2_A_3_A_1,
	E_7_A_2_A_3_A_2,
	E_7_A_2_A_3_A_3,
	E_7_A_2_A_3_A_4,
	E_7_A_2_A_3_A_5,
	E_7_A_2_A_3_A_5_A,
	E_7_A_2_A_3_A_5_A_1,
	E_7_A_2_A_3_A_5_A_2,
	E_7_A_2_A_3_A_5_A_3,
	E_7_A_2_A_3_A_5_A_3_A,
	E_7_A_2_A_3_A_5_A_3_B,
	E_7_A_2_A_3_A_5_A_3_C,
	E_7_A_2_A_3_A_5_A_4,
	E_7_A_2_A_3_A_5_A_5,
	E_7_A_2_A_3_A_5_A_5_A,
	E_7_A_2_A_3_A_5_A_5_B,
	E_7_A_2_A_3_A_5_B,
	E_7_A_2_A_3_A_5_B_1,
	E_7_A_2_A_3_A_5_B_2,
	E_7_A_2_A_3_A_5_B_3,
	E_7_A_2_A_3_A_5_B_4,
	E_7_A_2_A_3_B,
	E_7_A_2_A_3_B_1,
	E_7_A_2_A_3_B_2,
	E_7_A_2_A_3_B_3,
	E_7_A_2_A_3_B_4,
	E_7_A_2_A_3_B_4_A,
	E_7_A_2_A_3_B_4_B,
	E_7_A_2_A_3_B_5,
	E_7_A_2_A_3_B_6,
	E_7_A_2_A_3_B_7,
	E_7_A_2_A_3_B_8,
	E_7_A_2_A_3_B_8_A,
	E_7_A_2_A_3_B_8_B,
	E_7_A_2_A_3_B_9,
	E_7_A_2_A_3_B_10,
	E_7_A_2_A_3_B_11,
	E_7_A_2_A_3_B_12,
	E_7_A_2_A_3_B_13,
	E_7_A_2_A_3_B_13_A,
	E_7_A_2_A_3_B_13_B,
	E_7_A_2_B,
	E_7_A_2_B_1,
	E_7_B,
	E_N_1,
	E_N_2,
	E_N_2_A,
	E_N_2_A_1,
	E_N_2_A_1_A,
	E_N_2_A_1_B,
	E_N_2_B,
	E_7_1,
	E_8,
	E_9,
	E_10,
	E_11,
	E_12,
	E_13,
	E_14,
	E_15,
	E_16,
	E_17,
	E_18,
	E_19,
	E_20,
	E_21,
	E_22,
	E_23,
	E_24,
};

enum TextTensionType
{
	NORMAL_TENSION,
	LOW_TENSION,
	HIGH_TENSION,
	FATAL_TENSION,
};

enum DialogueEntityType
{
	INVALID_DIALOGUE_ENTITY,
	CHOICE_DIALOGUE,
	CELLPHONE_DIALOGUE,
	DARWIN_DIALOGUE,
	OSKAR_DIALOGUE,
	HUGO_DIALOGUE,
	BIG_DISEL_DIALOGUE,
};

struct TextDTO
{
	char* text = nullptr;
	int8_t playerTensionDelta = 0;
	TextTensionType tensionType = NORMAL_TENSION;
	DialogueEntityType entityTalking = INVALID_DIALOGUE_ENTITY;

	// Only > -1 if this is an option used as a mid-sentence interruption.
	// Value 0 means it will show the option from the beginning of the sntence. 100 Means at character 100
	int16_t characterIndexToInterrupt = k_invalidId;

	TextDTO(char* text, DialogueEntityType entity = CELLPHONE_DIALOGUE, int8_t playerTensionDelta = 0, TextTensionType tensionType = NORMAL_TENSION, 
			int16_t characterIndexToInterrupt = k_invalidId)
	{
		this->text = text;
		this->entityTalking = entity;
		this->playerTensionDelta = playerTensionDelta;
		this->tensionType = tensionType;
		this->characterIndexToInterrupt = characterIndexToInterrupt;
	}
};

TextDTO getTextInfo(TextType textTye);

enum DialogueAlignmentType
{
	DIALOGUE_CENTER_ALIGNED,
	DIALOGUE_LEFT_ALIGNED,
	DIALOGUE_RIGHT_ALIGNED
};

struct DialogueEntityDTO
{
	SDL_Color dialogueBoxColor;
	SDL_Color outlineColor;
	SDL_Color textColor;
	int32_t entityId = k_invalidId;

	Vec2 dialoguePositionOffset{ 0.f, 0.f };
	float speechIndicatorXPositionOffset = 0.f;
	DialogueAlignmentType dialogueAlignment = DIALOGUE_CENTER_ALIGNED;
};

// Some characters need their dialogue boxes to have dynamic position and etc, so they're declared as inline and changed at runtime
inline Vec2 s_darwinDialogueBoxPosittionOffset = { 6.f, 0.f };
inline DialogueEntityDTO s_currentDialogueEntityDTO{};
void updateDialogueColorsAndOffsetForEntity(DialogueEntityType entityTalking);

enum TextEffectType
{
	INVALID_EFFECT,
	//Colors
	PINK_EFFECT, // Love/happiness
	LIGHT_PINK_EFFECT, // Use for Rostov - Dad relationship
	BLUE_EFFECT, // Important things
	YELLOW_EFFECT, // Also important things
	RED_EFFECT, // Negative but not necessarily mad
	FATHER_EDWARD_EFFECT, // He has a custom color
	ROSTOV_EFFECT, // Same, custom color
	PA_EFFECT, // Same
	DARWIN_EFFECT, // Same
	HUGO_EFFECT, // Same
	LAUGH_EFFECT, // Characters jump + change from capital to lower letter
	//Wave
	WAVE_EFFECT, // Playful
	PINK_WAVE_EFFECT, // Playful + love/happiness
	//Shake
	INTERJECTION_EFFECT, // *cough* *ahem*, etc. Camera shake + show all characters at the same time + small delay at the end
	RED_SHAKE_EFFECT, // Camera shake + Mad / Objections
	BIG_RED_SHAKE_EFFECT, // Same as above, but even more exxagerated
	ALMOST_DEAD_EFFECT, // Used when characters are in waiting to die state. Applied automatically on top of other effects if talking character is waiting to die
	WAIT_EFFECT, // When used, the next character will only play after 0.5 seconds
	CHANGE_PLAYER_TENSION_EFFECT, // Used when rostov's tension should increase
	CHANGE_ENEMY_TENSION_EFFECT, // Used when the enemy's tension should increase
	//No Wait
	NO_WAIT_EFFECT, // If the last word didn't end ex: "Rostov your shift is o-". The wait time to move to the next dialogue is 0.5
};

TextEffectType getTextEffectTypeFromName(char* effectName);
