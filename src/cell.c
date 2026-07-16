/*
 * OMI Layer: ISA
 * Purpose: Omnicron-ISA implementation — Scope4 pack/unpack, cell profiles.
 * Authority: Non-authoritative declaration surface. Side-effect-free.
 */

#include "omnicron_cell.h"
#include "omnicron_isa.h"

/* ------------------------------------------------------------------ */
/* Scope4 pack/unpack                                                 */
/* ------------------------------------------------------------------ */

OmnicronScope4Result omnicron_scope4_pack(uint8_t value, uint8_t* out) {
    if (!out) return OMNICRON_SCOPE4_ERROR_NULL;
    if (value > 0x0F) return OMNICRON_SCOPE4_ERROR_RANGE;
    *out = value & 0x0F;
    return OMNICRON_SCOPE4_OK;
}

OmnicronScope4Result omnicron_scope4_unpack(uint8_t packed, uint8_t* out) {
    if (!out) return OMNICRON_SCOPE4_ERROR_NULL;
    if (packed > 0x0F) return OMNICRON_SCOPE4_ERROR_RANGE;
    *out = packed & 0x0F;
    return OMNICRON_SCOPE4_OK;
}

int omnicron_scope4_is_valid(uint8_t value) {
    return value <= 0x0F;
}

/* ------------------------------------------------------------------ */
/* CompactCell7                                                       */
/* ------------------------------------------------------------------ */

int omnicron_cell7_is_valid(OmnicronCompactCell7 cell) {
    return (cell & 0x80) == 0;
}

OmnicronScope4Result omnicron_cell7_pack(uint8_t value, OmnicronCompactCell7* out) {
    if (!out) return OMNICRON_SCOPE4_ERROR_NULL;
    if (value > 0x7F) return OMNICRON_SCOPE4_ERROR_RANGE;
    *out = value & 0x7F;
    return OMNICRON_SCOPE4_OK;
}

OmnicronScope4Result omnicron_cell7_unpack(OmnicronCompactCell7 cell, uint8_t* out) {
    if (!out) return OMNICRON_SCOPE4_ERROR_NULL;
    if (!omnicron_cell7_is_valid(cell)) return OMNICRON_SCOPE4_ERROR_RANGE;
    *out = cell & 0x7F;
    return OMNICRON_SCOPE4_OK;
}

/* ------------------------------------------------------------------ */
/* MiquelCell8 (proposed)                                             */
/* ------------------------------------------------------------------ */

int omnicron_cell8_is_valid(OmnicronMiquelCell8 cell) {
    (void)cell;
    return 1;
}

OmnicronScope4Result omnicron_cell8_pack(uint8_t value, OmnicronMiquelCell8* out) {
    if (!out) return OMNICRON_SCOPE4_ERROR_NULL;
    *out = value;
    return OMNICRON_SCOPE4_OK;
}

OmnicronScope4Result omnicron_cell8_unpack(OmnicronMiquelCell8 cell, uint8_t* out) {
    if (!out) return OMNICRON_SCOPE4_ERROR_NULL;
    *out = cell;
    return OMNICRON_SCOPE4_OK;
}

/* ------------------------------------------------------------------ */
/* Step counter                                                       */
/* ------------------------------------------------------------------ */

void omnicron_step_init(OmnicronStepCounter* counter, uint64_t max_steps) {
    if (!counter) return;
    counter->steps = 0;
    counter->max_steps = max_steps;
}

OmnicronIsaResult omnicron_step_increment(OmnicronStepCounter* counter) {
    if (!counter) return OMNICRON_ISA_ERROR_NULL_INPUT;
    if (counter->steps >= counter->max_steps) {
        return OMNICRON_ISA_ERROR_UNSPECIFIED;
    }
    counter->steps++;
    return OMNICRON_ISA_OK;
}

int omnicron_step_limit_reached(const OmnicronStepCounter* counter) {
    if (!counter) return 1;
    return counter->steps >= counter->max_steps;
}

/* ------------------------------------------------------------------ */
/* Observer boundary                                                  */
/* ------------------------------------------------------------------ */

void omnicron_observer_init(OmnicronObserver* observer, int layer) {
    if (!observer) return;
    observer->observing = 1;
    observer->layer = layer;
}

int omnicron_observer_is_active(const OmnicronObserver* observer) {
    if (!observer) return 0;
    return observer->observing;
}
