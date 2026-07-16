# TEST_PLAN — Omnicron-ISA

## Test Strategy

This document defines the test strategy for Omnicron-ISA.

## 1. Test Levels

### Level 1: Scope Operations

```text
test_scope4.c — pack/unpack Scope4
```

### Level 2: Hamming Operations

```text
test_hamming743.c — encode/check/correct/decode
```

### Level 3: Miquel Operations

```text
test_miquel844.c — encode/check/correct/decode
```

### Level 4: COBS Operations

```text
test_cobs.c — encode/decode
```

### Level 5: CONS Operations

```text
test_cons.c — link/next
```

### Level 6: Activation Operations

```text
test_activation.c — ternary activation
```

## 2. Required Tests

### 2.1 Scope Tests

```text
test_scope4_pack
  verify pack produces correct Scope4

test_scope4_unpack
  verify unpack recovers original bits

test_scope4_roundtrip
  verify unpack(pack(scope4)) = scope4
```

### 2.2 Hamming Tests

```text
test_h743_encode
  verify encode produces valid codeword

test_h743_check_valid
  verify check returns 0 for valid codeword

test_h743_check_single_error
  verify check identifies single-bit error

test_h743_correct
  verify correct recovers original codeword

test_h743_decode
  verify decode recovers original scope
```

### 2.3 Miquel Tests

```text
test_m844_encode
  verify encode produces valid codeword

test_m844_check_valid
  verify check returns 0 for valid codeword

test_m844_check_single_error
  verify check identifies single-point error

test_m844_correct
  verify correct recovers original codeword

test_m844_decode
  verify decode recovers original scope

test_m844_check_double_error
  verify check detects double-point error

test_m844_reject_double_error
  verify double-point error is rejected
```

### 2.4 COBS Tests

```text
test_cobs_encode_empty
  verify encode handles empty input

test_cobs_encode_single_zero
  verify encode handles single zero byte

test_cobs_encode_embedded_zeros
  verify encode handles embedded zeros

test_cobs_encode_254_byte_run
  verify encode handles 254-byte nonzero run

test_cobs_decode_valid
  verify decode recovers original data

test_cobs_roundtrip
  verify decode(encode(data)) = data
```

### 2.5 CONS Tests

```text
test_cons_link
  verify link creates CONS pair

test_cons_next
  verify next extracts CDR

test_cons_roundtrip
  verify next(link(car, cdr)) = cdr
```

### 2.6 Activation Tests

```text
test_activate3_invalid
  verify -1 for uncorrectable error

test_activate3_unresolved
  verify 0 for corrected but not validated

test_activate3_accepted
  verify +1 for validated and receipted
```

## 3. Test Vectors

### 3.1 Scope Vectors

```text
all 16 Scope4 values:
  (0,0,0,0) through (1,1,1,1)
```

### 3.2 Hamming Vectors

```text
16 valid codewords
128 single-bit corruptions
```

### 3.3 Miquel Vectors

```text
16 valid codewords
128 single-point corruptions
448 two-point corruptions
```

### 3.4 COBS Vectors

```text
empty input
single zero
embedded zeros
254-byte nonzero run
```

### 3.5 Activation Vectors

```text
invalid (-1)
unresolved (0)
accepted (+1)
```

## 4. Test Runner

```bash
make test
```

## 5. Success Criteria

```text
all tests pass
deterministic replay verified
non-authority defaults preserved
```