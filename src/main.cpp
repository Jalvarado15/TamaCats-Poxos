// ============================================================
//  main.cpp  — TamaGatos Poxos
//  SIM_NATIVE=1  → macOS native via lgfx::Panel_sdl
//  SIM_NATIVE=0  → ESP32-C3, GC9A01, SPI, Arduino
// ============================================================

#ifndef LGFX_USE_V1
#define LGFX_USE_V1 1
#endif

#if SIM_NATIVE == 1
// ----------------------------------------------------------------
//  Native / SDL2 target
// ----------------------------------------------------------------
#include <LovyanGFX.hpp>
#include <lgfx/v1/platforms/sdl/Panel_sdl.hpp>
#include <SDL2/SDL.h>
#include <cstdint>
#include <cstdlib>

class LGFX : public lgfx::LGFX_Device {
    lgfx::Panel_sdl _panel;
public:
    LGFX() {
        auto cfg        = _panel.config();
        cfg.memory_width  = 240;
        cfg.memory_height = 240;
        cfg.panel_width   = 240;
        cfg.panel_height  = 240;
        _panel.config(cfg);
        setPanel(&_panel);
    }
};

static inline uint32_t millis_now()
{
    return static_cast<uint32_t>(SDL_GetTicks());
}

#else
// ----------------------------------------------------------------
//  ESP32-C3 target
// ----------------------------------------------------------------
#include <Arduino.h>
#include <LovyanGFX.hpp>

class LGFX : public lgfx::LGFX_Device {
    lgfx::Panel_GC9A01 _panel;
    lgfx::Bus_SPI      _bus;
    lgfx::Light_PWM    _light;
public:
    LGFX() {
        // SPI bus
        {
            auto cfg         = _bus.config();
            cfg.spi_host     = SPI2_HOST;
            cfg.spi_mode     = 0;
            cfg.freq_write   = 40000000;
            cfg.freq_read    = 16000000;
            cfg.spi_3wire    = true;
            cfg.use_lock     = true;
            cfg.dma_channel  = SPI_DMA_CH_AUTO;
            cfg.pin_sclk     = 6;
            cfg.pin_mosi     = 7;
            cfg.pin_miso     = -1;
            cfg.pin_dc       = 1;
            _bus.config(cfg);
            _panel.setBus(&_bus);
        }
        // Panel
        {
            auto cfg              = _panel.config();
            cfg.pin_cs            = 10;
            cfg.pin_rst           = 0;
            cfg.pin_busy          = -1;
            cfg.panel_width       = 240;
            cfg.panel_height      = 240;
            cfg.offset_x          = 0;
            cfg.offset_y          = 0;
            cfg.offset_rotation   = 0;
            cfg.dummy_read_pixel  = 8;
            cfg.dummy_read_bits   = 1;
            cfg.readable          = false;
            cfg.invert            = true;
            cfg.rgb_order         = false;
            cfg.dlen_16bit        = false;
            cfg.bus_shared        = false;
            _panel.config(cfg);
        }
        // Backlight
        {
            auto cfg        = _light.config();
            cfg.pin_bl      = 8;
            cfg.invert      = false;
            cfg.freq        = 44100;
            cfg.pwm_channel = 7;
            _light.config(cfg);
            _panel.setLight(&_light);
        }
        setPanel(&_panel);
    }
};

static inline uint32_t millis_now() { return (uint32_t)millis(); }

#endif  // SIM_NATIVE

// ----------------------------------------------------------------
//  Common includes
// ----------------------------------------------------------------
#include "pet_logic.h"
#include "ui_renderer.h"

// ================================================================
//  Globals
// ================================================================
static LGFX              display;
static lgfx::LGFX_Sprite canvas(&display);

static PetController pet;
static UIRenderer    ui;

static MenuItem  g_selected = MENU_FEED;
static float     g_dayTime  = 0.5f;
static uint32_t  g_last_ms  = 0;

// ================================================================
//  Button state
// ================================================================
static bool btn_prev = false;
static bool btn_ok   = false;
static bool btn_back = false;

#if SIM_NATIVE == 1

static bool prev_left = false;
static bool prev_ret  = false;
static bool prev_esc  = false;

static void poll_buttons()
{
    btn_prev = btn_ok = btn_back = false;
    const Uint8* keys = SDL_GetKeyboardState(nullptr);
    if (!keys) return;

    bool cur_left = keys[SDL_SCANCODE_LEFT]   != 0;
    bool cur_ret  = keys[SDL_SCANCODE_RETURN] != 0;
    bool cur_esc  = keys[SDL_SCANCODE_ESCAPE] != 0;

    btn_prev = (cur_left && !prev_left);
    btn_ok   = (cur_ret  && !prev_ret);
    btn_back = (cur_esc  && !prev_esc);

    prev_left = cur_left;
    prev_ret  = cur_ret;
    prev_esc  = cur_esc;
}

#else  // ESP32

#define GPIO_BTN_PREV 2
#define GPIO_BTN_OK   3
#define GPIO_BTN_BACK 4

static bool lp = HIGH, lo = HIGH, lb = HIGH;

static void poll_buttons()
{
    bool p = (bool)digitalRead(GPIO_BTN_PREV);
    bool o = (bool)digitalRead(GPIO_BTN_OK);
    bool b = (bool)digitalRead(GPIO_BTN_BACK);
    btn_prev = (!p && lp);
    btn_ok   = (!o && lo);
    btn_back = (!b && lb);
    lp = p; lo = o; lb = b;
}

#endif

// ================================================================
//  Input → action
// ================================================================
static void handle_input()
{
    if (btn_prev)
        g_selected = static_cast<MenuItem>((g_selected + MENU_COUNT - 1) % MENU_COUNT);

    if (btn_ok) {
        switch (g_selected) {
            case MENU_FEED:  pet.feed();        break;
            case MENU_PLAY:  pet.play();        break;
            case MENU_CLEAN: pet.clean();       break;
            case MENU_SLEEP: pet.toggleSleep(); break;
            case MENU_PET: {
                PetId next = static_cast<PetId>(
                    (static_cast<int>(pet.getPet()) + 1) % 3);
                pet.selectPet(next);
                break;
            }
            default: break;
        }
    }

    if (btn_back)
        g_selected = static_cast<MenuItem>((g_selected + 1) % MENU_COUNT);
}

// ================================================================
//  Setup / loop
// ================================================================
static void app_setup()
{
    display.init();
    display.setRotation(0);
    display.setBrightness(200);

    canvas.setColorDepth(16);
    canvas.createSprite(240, 240);

    pet.init(CERECITA);

#if SIM_NATIVE != 1
    pinMode(GPIO_BTN_PREV,  INPUT_PULLUP);
    pinMode(GPIO_BTN_OK,    INPUT_PULLUP);
    pinMode(GPIO_BTN_BACK,  INPUT_PULLUP);
#endif

    g_last_ms = millis_now();
}

static void app_loop()
{
    uint32_t now = millis_now();
    uint32_t dt  = now - g_last_ms;
    g_last_ms    = now;

    // 10-minute day cycle
    g_dayTime += dt / 600000.0f;
    if (g_dayTime > 1.0f) g_dayTime -= 1.0f;

    poll_buttons();
    handle_input();
    pet.update(dt);

    ui.draw(canvas,
            pet.getStats(),
            pet.getState(),
            pet.getPet(),
            g_selected,
            g_dayTime);

    canvas.pushSprite(0, 0);
}

// ================================================================
//  Entry points
// ================================================================
#if SIM_NATIVE == 1

static int native_worker(bool* running)
{
    app_setup();
    while (running && *running) {
        app_loop();
        SDL_Delay(16);
    }
    return 0;
}

int main(int /*argc*/, char** /*argv*/)
{
    return lgfx::Panel_sdl::main(native_worker);
}

#else

void setup() { app_setup(); }
void loop()  { app_loop();  }

#endif