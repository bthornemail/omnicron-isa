# SPEC — Omnicron-ISA

## Specification

This document defines the complete specification for Omnicron-ISA.

## 1. Overview

Omnicron-ISA is an execution surface for encoded operations.

It extends OMI-ISA with scope, integrity, framing, continuation, projection, and activation operations.

It preserves deterministic replay and non-authority defaults.

## 2. Operations

### 2.1 Scope Operations

```c
uint8_t omnicron_scope_pack(uint8_t fs, uint8_t gs, uint8_t rs, uint8_t us);
void omnicron_scope_unpack(uint8_t scope4, uint8_t *fs, uint8_t *gs, uint8_t *rs, uint8_t *us);
```

### 2.2 Hamming [7,4,3] Operations

```c
uint8_t omnicron_h743_encode(uint8_t scope4);
uint8_t omnicron_h743_check(uint8_t cell7);
uint8_t omnicron_h743_correct(uint8_t cell7, uint8_t syndrome);
uint8_t omnicron_h743_decode(uint8_t cell7);
```

### 2.3 Miquel [8,4,4] Operations

```c
uint8_t omnicron_m844_encode(uint8_t scope4);
uint8_t omnicron_m844_check(uint8_t cell8);
uint8_t omnicron_m844_correct(uint8_t cell8, uint8_t syndrome);
uint8_t omnicron_m844_decode(uint8_t cell8);
```

### 2.4 COBS Operations

```c
uint16_t omnicron_cobs_encode(const uint8_t *input, uint16_t input_len,
                               uint8_t *output, uint16_t output_len);
uint16_t omnicron_cobs_decode(const uint8_t *input, uint16_t input_len,
                               uint8_t *output, uint16_t output_len);
```

### 2.5 CONS Operations

```c
void omnicron_cons_link(void *car, void *cdr, void **pair);
void *omnicron_cons_next(void *pair);
```

### 2.6 Activation Operations

```c
int8_t omnicron_activate3(int8_t integrity_result, uint8_t validation_result);
```

## 3. Invariants

```text
unpack(pack(scope4)) = scope4
decode(encode(cell)) = cell
correction restores single-point errors
double-point errors are detected and rejected
deterministic replay is preserved
fixed-width execution is preserved
```

## 4. Non-Authority

```text
execution is not validation
correction is not acceptance
activation is not receipt
projection is not authority
```