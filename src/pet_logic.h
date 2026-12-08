#pragma once
#include <cstdint>

enum PetId : uint8_t {
    CERECITA = 0,
    ARANDANO,
    MACHO
};

enum PetState : uint8_t {
    IDLE = 0,
    HAPPY,
    EATING,
    SLEEPING,
    SICK,
    DEAD
};

struct PetStats {
    uint8_t  hunger;      // 0 = starving, 100 = full
    uint8_t  happiness;   // 0 = miserable, 100 = ecstatic
    uint8_t  hygiene;     // 0 = filthy,   100 = clean
    uint8_t  energy;      // 0 = exhausted, 100 = rested
    uint32_t age_seconds;
};

class PetController {
public:
    PetController();

    void     init(PetId pet);
    void     selectPet(PetId pet);

    // dt_ms: elapsed milliseconds since last call
    void     update(uint32_t dt_ms);

    void     feed();
    void     play();
    void     clean();
    void     toggleSleep();

    PetState getState()  const;
    PetStats getStats()  const;
    PetId    getPet()    const;

private:
    PetId    _pet;
    PetState _state;
    PetStats _stats;

    uint32_t _accum_ms;      // accumulator for tick timing
    uint32_t _action_ms;     // time spent in transient state

    static constexpr uint32_t TICK_MS        = 1000u;   // stat decay every second
    static constexpr uint32_t ACTION_DURATION = 3000u;  // ms for EATING / HAPPY anim

    static uint8_t clamp(int v);
    void     applyDecay();
    void     evaluateState();
};
