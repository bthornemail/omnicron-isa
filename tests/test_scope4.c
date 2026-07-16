/*
 * OMI Layer: ISA
 * Purpose: Test Scope4 pack/unpack roundtrip.
 * Authority: Non-authoritative test surface.
 */

#include <stdio.h>
#include <assert.h>
#include "omnicron_cell.h"
#include "omnicron_isa.h"

int main(void) {
    printf("=== test_scope4 ===\n");
    
    /* Test Scope4 pack/unpack roundtrip */
    for (uint8_t i = 0; i <= 0x0F; i++) {
        uint8_t packed;
        uint8_t unpacked;
        
        assert(omnicron_scope4_pack(i, &packed) == OMNICRON_SCOPE4_OK);
        assert(packed == (i & 0x0F));
        
        assert(omnicron_scope4_unpack(packed, &unpacked) == OMNICRON_SCOPE4_OK);
        assert(unpacked == (i & 0x0F));
        
        assert(omnicron_scope4_is_valid(i) == 1);
    }
    printf("  scope4 roundtrip 0x0..0xF: PASS\n");
    
    /* Test invalid values */
    uint8_t packed;
    assert(omnicron_scope4_pack(0x10, &packed) == OMNICRON_SCOPE4_ERROR_RANGE);
    assert(omnicron_scope4_pack(0xFF, &packed) == OMNICRON_SCOPE4_ERROR_RANGE);
    assert(omnicron_scope4_is_valid(0x10) == 0);
    printf("  scope4 invalid rejection: PASS\n");
    
    /* Test null input */
    assert(omnicron_scope4_pack(0, NULL) == OMNICRON_SCOPE4_ERROR_NULL);
    assert(omnicron_scope4_unpack(0, NULL) == OMNICRON_SCOPE4_ERROR_NULL);
    printf("  scope4 null rejection: PASS\n");
    
    /* Test CompactCell7 */
    OmnicronCompactCell7 cell7;
    assert(omnicron_cell7_is_valid(0x00) == 1);
    assert(omnicron_cell7_is_valid(0x7F) == 1);
    assert(omnicron_cell7_is_valid(0x80) == 0);
    printf("  cell7 validation: PASS\n");
    
    assert(omnicron_cell7_pack(0x7F, &cell7) == OMNICRON_SCOPE4_OK);
    assert(cell7 == 0x7F);
    assert(omnicron_cell7_pack(0x80, &cell7) == OMNICRON_SCOPE4_ERROR_RANGE);
    printf("  cell7 pack: PASS\n");
    
    uint8_t cell7_unpacked;
    assert(omnicron_cell7_unpack(0x3F, &cell7_unpacked) == OMNICRON_SCOPE4_OK);
    assert(cell7_unpacked == 0x3F);
    assert(omnicron_cell7_unpack(0x80, &cell7_unpacked) == OMNICRON_SCOPE4_ERROR_RANGE);
    printf("  cell7 unpack: PASS\n");
    
    /* Test MiquelCell8 */
    OmnicronMiquelCell8 cell8;
    assert(omnicron_cell8_is_valid(0x00) == 1);
    assert(omnicron_cell8_is_valid(0xFF) == 1);
    printf("  cell8 validation: PASS\n");
    
    assert(omnicron_cell8_pack(0xFF, &cell8) == OMNICRON_SCOPE4_OK);
    assert(cell8 == 0xFF);
    printf("  cell8 pack: PASS\n");
    
    uint8_t cell8_unpacked;
    assert(omnicron_cell8_unpack(0xAB, &cell8_unpacked) == OMNICRON_SCOPE4_OK);
    assert(cell8_unpacked == 0xAB);
    printf("  cell8 unpack: PASS\n");
    
    /* Test step counter */
    OmnicronStepCounter step;
    omnicron_step_init(&step, 100);
    assert(step.steps == 0);
    assert(step.max_steps == 100);
    assert(omnicron_step_limit_reached(&step) == 0);
    
    for (int i = 0; i < 100; i++) {
        assert(omnicron_step_increment(&step) == OMNICRON_ISA_OK);
    }
    assert(omnicron_step_limit_reached(&step) == 1);
    assert(omnicron_step_increment(&step) == OMNICRON_ISA_ERROR_UNSPECIFIED);
    printf("  step counter: PASS\n");
    
    /* Test observer */
    OmnicronObserver observer;
    omnicron_observer_init(&observer, 8);
    assert(observer.observing == 1);
    assert(observer.layer == 8);
    assert(omnicron_observer_is_active(&observer) == 1);
    printf("  observer: PASS\n");
    
    printf("=== ALL TESTS PASS ===\n");
    return 0;
}
