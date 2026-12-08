#pragma once
#include <cstdint>

// 48x48 RGB565 sprite frames.
// Chroma-key: 0x07E0 (pure green) = transparent.
// All frames are solid-colour placeholders; replace with real artwork.
// Frame index layout: SPRITES[PetId][PetState]

static const uint16_t SPR_CERECITA_IDLE   [48*48] = { [0 ... 48*48-1] = 0xF800 }; // red
static const uint16_t SPR_CERECITA_HAPPY  [48*48] = { [0 ... 48*48-1] = 0xFD20 }; // orange
static const uint16_t SPR_CERECITA_EATING [48*48] = { [0 ... 48*48-1] = 0xFFE0 }; // yellow
static const uint16_t SPR_CERECITA_SLEEP  [48*48] = { [0 ... 48*48-1] = 0x001F }; // blue
static const uint16_t SPR_CERECITA_SICK   [48*48] = { [0 ... 48*48-1] = 0x07FF }; // cyan
static const uint16_t SPR_CERECITA_DEAD   [48*48] = { [0 ... 48*48-1] = 0x4208 }; // grey

static const uint16_t SPR_ARANDANO_IDLE   [48*48] = { [0 ... 48*48-1] = 0x781F }; // violet
static const uint16_t SPR_ARANDANO_HAPPY  [48*48] = { [0 ... 48*48-1] = 0xF81F }; // magenta
static const uint16_t SPR_ARANDANO_EATING [48*48] = { [0 ... 48*48-1] = 0xFFE0 }; // yellow
static const uint16_t SPR_ARANDANO_SLEEP  [48*48] = { [0 ... 48*48-1] = 0x001F }; // blue
static const uint16_t SPR_ARANDANO_SICK   [48*48] = { [0 ... 48*48-1] = 0x07FF }; // cyan
static const uint16_t SPR_ARANDANO_DEAD   [48*48] = { [0 ... 48*48-1] = 0x4208 }; // grey

static const uint16_t SPR_MACHO_IDLE      [48*48] = { [0 ... 48*48-1] = 0x07E0 ^ 0xFFFF }; // dark teal
static const uint16_t SPR_MACHO_HAPPY     [48*48] = { [0 ... 48*48-1] = 0x3666 }; // teal
static const uint16_t SPR_MACHO_EATING    [48*48] = { [0 ... 48*48-1] = 0xFFE0 }; // yellow
static const uint16_t SPR_MACHO_SLEEP     [48*48] = { [0 ... 48*48-1] = 0x001F }; // blue
static const uint16_t SPR_MACHO_SICK      [48*48] = { [0 ... 48*48-1] = 0x07FF }; // cyan
static const uint16_t SPR_MACHO_DEAD      [48*48] = { [0 ... 48*48-1] = 0x4208 }; // grey

// SPRITES[pet][state]
static const uint16_t* const SPRITES[3][6] = {
    { SPR_CERECITA_IDLE, SPR_CERECITA_HAPPY, SPR_CERECITA_EATING,
      SPR_CERECITA_SLEEP, SPR_CERECITA_SICK, SPR_CERECITA_DEAD },
    { SPR_ARANDANO_IDLE, SPR_ARANDANO_HAPPY, SPR_ARANDANO_EATING,
      SPR_ARANDANO_SLEEP, SPR_ARANDANO_SICK, SPR_ARANDANO_DEAD },
    { SPR_MACHO_IDLE,    SPR_MACHO_HAPPY,    SPR_MACHO_EATING,
      SPR_MACHO_SLEEP,   SPR_MACHO_SICK,     SPR_MACHO_DEAD    },
};
