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
/* CompactCell7 — 7-bit encoded codeword                               */
/* ------------------------------------------------------------------ */

typedef uint8_t OmnicronCompactCell7;

/* Validate a CompactCell7 (bits 0..6, bit 7 must be zero) */
int omnicron_cell7_is_valid(OmnicronCompactCell7 cell);

/* Pack 7-bit value into CompactCell7 */
OmnicronScope4Result omnicron_cell7_pack(uint8_t value, OmnicronCompactCell7* out);

/* Unpack CompactCell7 to 7-bit value */
OmnicronScope4Result omnicron_cell7_unpack(OmnicronCompactCell7 cell, uint8_t* out);

/* ------------------------------------------------------------------ */
/* MiquelCell8 — 8-bit encoded codeword (proposed)                     */
/* ------------------------------------------------------------------ */

typedef uint8_t OmnicronMiquelCell8;

/* Validate a MiquelCell8 (bits 0..7) */
int omnicron_cell8_is_valid(OmnicronMiquelCell8 cell);

/* Pack 8-bit value into MiquelCell8 */
OmnicronScope4Result omnicron_cell8_pack(uint8_t value, OmnicronMiquelCell8* out);

/* Unpack MiquelCell8 to 8-bit value */
OmnicronScope4Result omnicron_cell8_unpack(OmnicronMiquelCell8 cell, uint8_t* out);

#ifdef __cplusplus
}
#endif

#endif /* OMNICRON_CELL_H */
