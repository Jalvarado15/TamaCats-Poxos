#include "pet_logic.h"

// ---------------------------------------------------------------------------
// Decay rates per second (subtracted each TICK).  Tunable per pet via table.
// ---------------------------------------------------------------------------
struct PetProfile {
    uint8_t hunger_decay;    // how fast hunger drops
    uint8_t happiness_decay;
    uint8_t hygiene_decay;
    uint8_t energy_decay;    // while awake; sleeping restores energy instead
};

static const PetProfile PROFILES[3] = {
    // CERECITA – average balanced pet
    { 2, 2, 1, 1 },
    // ARANDANO – lazier, needs more sleep, gets dirty fast
    { 2, 1, 2, 2 },
    // MACHO – hungrier, happy-go-lucky, stays clean longer
    { 3, 1, 1, 1 },
};

// ---------------------------------------------------------------------------

uint8_t PetController::clamp(int v) {
    if (v < 0)   return 0;
    if (v > 100) return 100;
    return static_cast<uint8_t>(v);
}

PetController::PetController()
    : _pet(CERECITA), _state(IDLE), _accum_ms(0), _action_ms(0)
{
    _stats = { 80, 80, 80, 80, 0 };
}

void PetController::init(PetId pet) {
    _pet      = pet;
    _state    = IDLE;
    _accum_ms = 0;
    _action_ms= 0;
    _stats    = { 80, 80, 80, 80, 0 };
}

void PetController::selectPet(PetId pet) {
    init(pet);
}

// ---------------------------------------------------------------------------
// update – call every frame with actual elapsed ms
// ---------------------------------------------------------------------------
void PetController::update(uint32_t dt_ms) {
    if (_state == DEAD) return;

    // Age always advances
    _stats.age_seconds += dt_ms / 1000u;

    // Transient action timer
    if (_state == EATING || _state == HAPPY) {
        _action_ms += dt_ms;
        if (_action_ms >= ACTION_DURATION) {
            _action_ms = 0;
            _state     = IDLE;
        }
    }

    // Stat decay accumulator
    _accum_ms += dt_ms;
    while (_accum_ms >= TICK_MS) {
        _accum_ms -= TICK_MS;
        applyDecay();
    }

    evaluateState();
}

void PetController::applyDecay() {
    const PetProfile& p = PROFILES[static_cast<int>(_pet)];

    if (_state == SLEEPING) {
        // Sleeping: restore energy, still get hungry, skip happiness/hygiene decay
        _stats.energy  = clamp(_stats.energy  + 3);
        _stats.hunger  = clamp(_stats.hunger  - p.hunger_decay);
        _stats.hygiene = clamp(_stats.hygiene - p.hygiene_decay);
    } else {
        _stats.hunger    = clamp(_stats.hunger    - p.hunger_decay);
        _stats.happiness = clamp(_stats.happiness - p.happiness_decay);
        _stats.hygiene   = clamp(_stats.hygiene   - p.hygiene_decay);
        _stats.energy    = clamp(_stats.energy    - p.energy_decay);
    }
}

void PetController::evaluateState() {
    // Don't override transient states mid-animation
    if (_state == EATING || _state == HAPPY) return;

    // Death threshold
    if (_stats.hunger == 0 || _stats.energy == 0) {
        _state = DEAD;
        return;
    }

    // Sick: multiple stats critically low
    int critical = 0;
    if (_stats.hunger    < 20) ++critical;
    if (_stats.happiness < 20) ++critical;
    if (_stats.hygiene   < 20) ++critical;
    if (critical >= 2) {
        _state = SICK;
        return;
    }

    // Sleeping state is only exited via toggleSleep()
    if (_state == SLEEPING) return;

    _state = IDLE;
}

// ---------------------------------------------------------------------------
// Actions
// ---------------------------------------------------------------------------
void PetController::feed() {
    if (_state == DEAD || _state == SLEEPING) return;
    _stats.hunger = clamp(_stats.hunger + 30);
    _state        = EATING;
    _action_ms    = 0;
}

void PetController::play() {
    if (_state == DEAD || _state == SLEEPING) return;
    _stats.happiness = clamp(_stats.happiness + 25);
    _stats.energy    = clamp(_stats.energy    - 10);
    _stats.hygiene   = clamp(_stats.hygiene   - 5);
    _state           = HAPPY;
    _action_ms       = 0;
}

void PetController::clean() {
    if (_state == DEAD || _state == SLEEPING) return;
    _stats.hygiene   = clamp(_stats.hygiene   + 40);
    _stats.happiness = clamp(_stats.happiness + 5);
}

void PetController::toggleSleep() {
    if (_state == DEAD) return;
    if (_state == SLEEPING) {
        _state = IDLE;
    } else {
        _state     = SLEEPING;
        _action_ms = 0;
    }
}

// ---------------------------------------------------------------------------
// Getters
// ---------------------------------------------------------------------------
PetState PetController::getState() const { return _state; }
PetStats PetController::getStats() const { return _stats; }
PetId    PetController::getPet()   const { return _pet;   }
