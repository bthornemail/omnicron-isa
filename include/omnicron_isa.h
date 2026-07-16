/*
 * OMI Layer: ISA
 * Purpose: Omnicron-ISA execution semantics — deterministic step discipline.
 * Authority: Non-authoritative declaration surface. Side-effect-free.
 *
 * Defines execution result flags and deterministic error results.
 * No networking, mesh, radio, browser, firmware, or legacy parser behavior.
 */

#ifndef OMNICRON_ISA_H
#define OMNICRON_ISA_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ------------------------------------------------------------------ */
/* Execution result flags                                             */
/* ------------------------------------------------------------------ */

typedef enum {
    OMNICRON_ISA_OK                 = 0,
    OMNICRON_ISA_ERROR_NULL_INPUT   = 1,
    OMNICRON_ISA_ERROR_SCOPE_MALFORMED = 2,
    OMNICRON_ISA_ERROR_SCOPE_NO_PREFIX  = 3,
    OMNICRON_ISA_ERROR_SCOPE_BAD_PREFIX = 4,
    OMNICRON_ISA_ERROR_SCOPE_TOO_LONG   = 5,
    OMNICRON_ISA_ERROR_INVALID_GAUGE    = 6,
    OMNICRON_ISA_ERROR_UNSPECIFIED      = 7
} OmnicronIsaResult;

/* ------------------------------------------------------------------ */
/* Step counter                                                       */
/* ------------------------------------------------------------------ */

typedef struct {
    uint64_t steps;
    uint64_t max_steps;
} OmnicronStepCounter;

/* Initialize step counter */
void omnicron_step_init(OmnicronStepCounter* counter, uint64_t max_steps);

/* Increment step counter */
OmnicronIsaResult omnicron_step_increment(OmnicronStepCounter* counter);

/* Check if step limit reached */
int omnicron_step_limit_reached(const OmnicronStepCounter* counter);

/* ------------------------------------------------------------------ */
/* Observer boundary                                                  */
/* ------------------------------------------------------------------ */

typedef struct {
    int observing;
    int layer;
} OmnicronObserver;

/* Initialize observer */
void omnicron_observer_init(OmnicronObserver* observer, int layer);

/* Check if observer is active */
int omnicron_observer_is_active(const OmnicronObserver* observer);

#ifdef __cplusplus
}
#endif

#endif /* OMNICRON_ISA_H */
