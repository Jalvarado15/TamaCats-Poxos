#include "ui_renderer.h"
#include "sprites_placeholder.h"
#include <cmath>

static constexpr uint16_t CHROMA_KEY = 0x07E0;
static constexpr float    DEG2RAD    = 3.14159265f / 180.0f;

// ---- colour palette (RGB888) -------------------------------------------
static constexpr uint32_t C_HUN      = 0xFF6B35;
static constexpr uint32_t C_JOY      = 0xFFD700;
static constexpr uint32_t C_HYG      = 0x4FC3F7;
static constexpr uint32_t C_ENE      = 0x81C784;

// ---- icon pixel glyphs (10x10, 1-bit rows) -----------------------------
static const uint16_t ICON_GLYPHS[5][10] = {
    // FEED
    { 0b0000000000, 0b0111111110, 0b1111111111, 0b1111111111,
      0b0111111110, 0b0001111000, 0b0001111000, 0b0011111100,
      0b0111111110, 0b0000000000 },
    // PLAY
    { 0b0010001000, 0b0111011100, 0b0111011100, 0b0010001000,
      0b0001110000, 0b0011111000, 0b0111111100, 0b0111111100,
      0b0011111000, 0b0000000000 },
    // CLEAN
    { 0b0000100000, 0b0001110000, 0b0011111000, 0b0111111100,
      0b0111111100, 0b1111111110, 0b1111111110, 0b0111111100,
      0b0011111000, 0b0000000000 },
    // SLEEP
    { 0b0000000000, 0b0001111100, 0b0000111000, 0b0001110000,
      0b0001111100, 0b0000000000, 0b0000111000, 0b0000110000,
      0b0000111000, 0b0000000000 },
    // PET (cat silhouette)
    { 0b1100000011, 0b1110000111, 0b0111111110, 0b0111111110,
      0b1111111111, 0b1111111111, 0b0111111110, 0b0011111100,
      0b0001111000, 0b0000000000 },
};

// ---- helpers -----------------------------------------------------------
static inline uint32_t lerpColor(uint32_t a, uint32_t b, float t)
{
    uint8_t ar=(a>>16)&0xFF, ag=(a>>8)&0xFF, ab=a&0xFF;
    uint8_t br=(b>>16)&0xFF, bg=(b>>8)&0xFF, bb=b&0xFF;
    return ((uint32_t)(ar + t*(br-ar)) << 16) |
           ((uint32_t)(ag + t*(bg-ag)) <<  8) |
            (uint32_t)(ab + t*(bb-ab));
}

// ---- UIRenderer::draw --------------------------------------------------
void UIRenderer::draw(LGFX_Sprite& c,
                      const PetStats& stats,
                      PetState state,
                      PetId    pet,
                      MenuItem selected,
                      float    dayTime)
{
    drawBackground(c, dayTime);
    drawPetName   (c, pet);
    drawStateName (c, state);
    drawStatBars  (c, stats);
    drawSprite    (c, pet, state);
    drawIconBar   (c, selected);
}

void UIRenderer::drawBackground(LGFX_Sprite& c, float dayTime)
{
    float t = (dayTime < 0.5f) ? dayTime * 2.0f : (1.0f - dayTime) * 2.0f;
    uint32_t bg = lerpColor(0x0A0A1E, 0x1A1A4A, t);

    uint8_t r = (bg >> 16) & 0xFF;
    uint8_t g = (bg >>  8) & 0xFF;
    uint8_t b =  bg        & 0xFF;

    c.fillScreen(c.color888(r, g, b));
    c.drawCircle(120, 120, 118, c.color888(0x44, 0x44, 0x88));
    c.drawCircle(120, 120, 117, c.color888(0x22, 0x22, 0x55));
}

static const char* PET_NAMES[3]   = { "CERECITA", "ARANDANO", "MACHO" };
static const char* STATE_NAMES[6] = { "IDLE","HAPPY","EATING","SLEEPING","SICK","DEAD" };
static const uint32_t STATE_COLS[6] = {
    0xAAAAAA, 0xFFD700, 0xFF6B35, 0x4FC3F7, 0xFF4444, 0x888888
};

void UIRenderer::drawPetName(LGFX_Sprite& c, PetId pet)
{
    c.setTextDatum(lgfx::middle_center);
    c.setTextColor(c.color888(0xFF, 0xFF, 0xFF));
    c.setTextSize(1);
    c.drawString(PET_NAMES[static_cast<int>(pet)], 120, 22);
}

void UIRenderer::drawStateName(LGFX_Sprite& c, PetState state)
{
    int i = static_cast<int>(state);
    uint32_t col = STATE_COLS[i];
    c.setTextDatum(lgfx::middle_center);
    c.setTextColor(c.color888((col>>16)&0xFF, (col>>8)&0xFF, col&0xFF));
    c.setTextSize(1);
    c.drawString(STATE_NAMES[i], 120, 36);
}

void UIRenderer::drawArcBar(LGFX_Sprite& c,
                             const char*  label,
                             uint8_t      value,
                             int16_t cx, int16_t cy,
                             int16_t r0, int16_t r1,
                             int16_t startAngle, int16_t endAngle,
                             uint32_t color)
{
    c.drawArc(cx, cy, r1, r0, startAngle, endAngle,
              c.color888(0x22, 0x22, 0x44));

    int16_t fillEnd = startAngle +
        (int16_t)((endAngle - startAngle) * value / 100);
    if (fillEnd > startAngle) {
        c.fillArc(cx, cy, r1, r0, startAngle, fillEnd,
                  c.color888((color>>16)&0xFF, (color>>8)&0xFF, color&0xFF));
    }

    float midRad = (startAngle + endAngle) * 0.5f * DEG2RAD;
    int16_t lx = (int16_t)(cx + cosf(midRad) * (r1 + 9));
    int16_t ly = (int16_t)(cy + sinf(midRad) * (r1 + 9));
    c.setTextDatum(lgfx::middle_center);
    c.setTextColor(c.color888(0xCC, 0xCC, 0xCC));
    c.setTextSize(1);
    c.drawString(label, lx, ly);
}

void UIRenderer::drawStatBars(LGFX_Sprite& c, const PetStats& stats)
{
    drawArcBar(c, "HUN", stats.hunger,    120, 120, 76, 86, 200, 250, C_HUN);
    drawArcBar(c, "JOY", stats.happiness, 120, 120, 76, 86, 290, 340, C_JOY);
    drawArcBar(c, "HYG", stats.hygiene,   120, 120, 76, 86,  20,  70, C_HYG);
    drawArcBar(c, "ENE", stats.energy,    120, 120, 76, 86, 110, 160, C_ENE);
}

void UIRenderer::drawSprite(LGFX_Sprite& c, PetId pet, PetState state)
{
    const uint16_t* frame =
        SPRITES[static_cast<int>(pet)][static_cast<int>(state)];
    const int16_t ox = 120 - 24;
    const int16_t oy = 120 - 24;

    for (int y = 0; y < 48; ++y) {
        for (int x = 0; x < 48; ++x) {
            uint16_t px = frame[y * 48 + x];
            if (px == CHROMA_KEY) continue;
            uint8_t r = (px >> 11) << 3;
            uint8_t g = ((px >> 5) & 0x3F) << 2;
            uint8_t b = (px & 0x1F) << 3;
            c.drawPixel(ox + x, oy + y, c.color888(r, g, b));
        }
    }
}

static void drawGlyph(LGFX_Sprite& c, int16_t cx, int16_t cy,
                      int idx, uint32_t fg32)
{
    uint32_t fg = c.color888((fg32>>16)&0xFF, (fg32>>8)&0xFF, fg32&0xFF);
    for (int row = 0; row < 10; ++row) {
        uint16_t mask = ICON_GLYPHS[idx][row];
        for (int col = 0; col < 10; ++col) {
            if (mask & (1 << (9 - col)))
                c.drawPixel(cx - 5 + col, cy - 5 + row, fg);
        }
    }
}

void UIRenderer::drawIconBar(LGFX_Sprite& c, MenuItem selected)
{
    static const int16_t IX[5] = { 60,  90, 120, 150, 180 };
    static const int16_t IY[5] = { 205, 215, 218, 215, 205 };

    for (int i = 0; i < MENU_COUNT; ++i) {
        bool sel = (static_cast<MenuItem>(i) == selected);
        if (sel) {
            c.fillCircle(IX[i], IY[i], 9, c.color888(0x33, 0x33, 0x66));
            c.drawCircle(IX[i], IY[i], 9, c.color888(0xAA, 0xAA, 0xFF));
        }
        drawGlyph(c, IX[i], IY[i], i, sel ? 0xFFFFFF : 0x555577);
    }
}
