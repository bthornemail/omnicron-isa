# SEMANTICS — Omnicron-ISA

## Semantic Definitions

This document defines the formal semantics of Omnicron-ISA operations.

## 1. Scope Semantics

### 1.1 SCOPE_PACK

```text
SCOPE_PACK(fs, gs, rs, us) =
  (fs << 3) | (gs << 2) | (rs << 1) | us
```

### 1.2 SCOPE_UNPACK

```text
SCOPE_UNPACK(scope4) =
  fs = (scope4 >> 3) & 1
  gs = (scope4 >> 2) & 1
  rs = (scope4 >> 1) & 1
  us = scope4 & 1
```

## 2. Hamming Semantics

### 2.1 H743_ENCODE

```text
H743_ENCODE(scope4) =
  position 1 = fs XOR gs XOR us
  position 2 = fs XOR rs XOR us
  position 3 = fs
  position 4 = gs XOR rs XOR us
  position 5 = gs
  position 6 = rs
  position 7 = us
```

### 2.2 H743_CHECK

```text
H743_CHECK(cell7) =
  s1 = cell7[1] XOR cell7[3] XOR cell7[5] XOR cell7[7]
  s2 = cell7[2] XOR cell7[3] XOR cell7[6] XOR cell7[7]
  s4 = cell7[4] XOR cell7[5] XOR cell7[6] XOR cell7[7]
  syndrome = s1 | (s2 << 1) | (s4 << 2)
```

## 3. Miquel Semantics

### 3.1 M844_ENCODE

```text
M844_ENCODE(scope4) =
  P000 = bit 0 of scope4
  P001 = bit 1 of scope4
  P010 = bit 2 of scope4
  P011 = parity of P000, P001, P010
  P100 = bit 3 of scope4
  P101 = parity of P000, P001, P100
  P110 = parity of P000, P010, P100
  P111 = parity of P001, P010, P100
```

### 3.2 M844_CHECK

```text
M844_CHECK(cell8) =
  LOGOS− = cell8[P000] XOR cell8[P001] XOR cell8[P010] XOR cell8[P011]
  LOGOS+ = cell8[P100] XOR cell8[P101] XOR cell8[P110] XOR cell8[P111]
  NOMOS− = cell8[P000] XOR cell8[P001] XOR cell8[P100] XOR cell8[P101]
  NOMOS+ = cell8[P010] XOR cell8[P011] XOR cell8[P110] XOR cell8[P111]
  PATHOS− = cell8[P000] XOR cell8[P010] XOR cell8[P100] XOR cell8[P110]
  PATHOS+ = cell8[P001] XOR cell8[P011] XOR cell8[P101] XOR cell8[P111]
  syndrome = LOGOS− | (LOGOS+ << 1) | (NOMOS− << 2) | (NOMOS+ << 3) | (PATHOS− << 4) | (PATHOS+ << 5)
```

## 4. COBS Semantics

### 4.1 COBS_ENCODE

```text
COBS_ENCODE(input) =
  scan for zero bytes
  replace zeros with code bytes
  insert code bytes at run boundaries
```

### 4.2 COBS_DECODE

```text
COBS_DECODE(input) =
  read code byte
  extract N−1 nonzero bytes
  insert zero byte if N < 0xFF
  continue until frame end
```

## 5. CONS Semantics

### 5.1 CONS_LINK

```text
CONS_LINK(car, cdr) =
  pair = {car, cdr}
```

### 5.2 CONS_NEXT

```text
CONS_NEXT(pair) =
  cdr of pair
```

## 6. Activation Semantics

### 6.1 ACTIVATE3

```text
ACTIVATE3(integrity_result, validation_result) =
  if integrity_result = -1: -1
  if integrity_result = 0 and validation_result = rejected: -1
  if integrity_result = 0 and validation_result = accepted: +1
```