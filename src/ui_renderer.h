#pragma once
#include <cstdint>
#include <LovyanGFX.hpp>
#include "pet_logic.h"

enum MenuItem : uint8_t {
    MENU_FEED  = 0,
    MENU_PLAY,
    MENU_CLEAN,
    MENU_SLEEP,
    MENU_PET,
    MENU_COUNT
};

class UIRenderer {
public:
    void draw(LGFX_Sprite&    canvas,
              const PetStats& stats,
              PetState        state,
              PetId           pet,
              MenuItem        selected,
              float           dayTime);

private:
    void drawBackground(LGFX_Sprite& c, float dayTime);
    void drawPetName   (LGFX_Sprite& c, PetId pet);
    void drawStateName (LGFX_Sprite& c, PetState state);
    void drawStatBars  (LGFX_Sprite& c, const PetStats& stats);
    void drawSprite    (LGFX_Sprite& c, PetId pet, PetState state);
    void drawIconBar   (LGFX_Sprite& c, MenuItem selected);

    void drawArcBar(LGFX_Sprite& c,
                    const char*  label,
                    uint8_t      value,
                    int16_t      cx,  int16_t cy,
                    int16_t      r0,  int16_t r1,
                    int16_t      startAngle, int16_t endAngle,
                    uint32_t     color);
};
