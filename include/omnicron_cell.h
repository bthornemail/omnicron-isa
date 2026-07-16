/*
 * OMI Layer: ISA
 * Purpose: Omnicron-ISA cell definitions — Scope4, CompactCell7, MiquelCell8.
 * Authority: Non-authoritative declaration surface. Side-effect-free.
 *
 * Defines cell profiles for epistemic scope representation.
 * No execution, validation, or receipt creation.
 */

#ifndef OMNICRON_CELL_H
#define OMNICRON_CELL_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ------------------------------------------------------------------ */
/* Scope4 — 4-bit epistemic scope                                     */
/* ------------------------------------------------------------------ */

typedef enum {
    OMNICRON_SCOPE4_OK           = 0,
    OMNICRON_SCOPE4_ERROR_NULL   = 1,
    OMNICRON_SCOPE4_ERROR_RANGE  = 2
} OmnicronScope4Result;

/* Pack a 4-bit scope value (0x0..0xF) */
OmnicronScope4Result omnicron_scope4_pack(uint8_t value, uint8_t* out);

/* Unpack a 4-bit scope value */
OmnicronScope4Result omnicron_scope4_unpack(uint8_t packed, uint8_t* out);

/* Validate a 4-bit scope value */
int omnicron_scope4_is_valid(uint8_t value);

/* ------------------------------------------------------------------ */
/* CompactCell7 — 7-field cell profile                                */
/* ------------------------------------------------------------------ */

typedef struct {
    uint8_t scope;      /* 4-bit scope */
    uint8_t gauge;      /* gauge code */
    uint16_t fs;        /* source frame */
    uint16_t gs;        /* target frame */
    uint32_t relation;  /* relation field */
} OmnicronCompactCell7;

/* Initialize a CompactCell7 */
void omnicron_cell7_init(OmnicronCompactCell7* cell);

/* Pack scope into CompactCell7 */
OmnicronScope4Result omnicron_cell7_set_scope(
    OmnicronCompactCell7* cell, 
    uint8_t scope
);

/* ------------------------------------------------------------------ */
/* MiquelCell8 — 8-field cell profile (proposed)                      */
/* ------------------------------------------------------------------ */

typedef struct {
    uint8_t scope;      /* 4-bit scope */
    uint8_t gauge;      /* gauge code */
    uint16_t fs;        /* source frame */
    uint16_t gs;        /* target frame */
    uint16_t rs;        /* relay frame */
    uint32_t relation;  /* relation field */
} OmnicronMiquelCell8;

/* Initialize a MiquelCell8 */
void omnicron_cell8_init(OmnicronMiquelCell8* cell);

/* Pack scope into MiquelCell8 */
OmnicronScope4Result omnicron_cell8_set_scope(
    OmnicronMiquelCell8* cell, 
    uint8_t scope
);

#ifdef __cplusplus
}
#endif

#endif /* OMNICRON_CELL_H */
