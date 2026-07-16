# ISA — Omnicron-ISA

## Instruction Set Architecture

This document defines the instruction set for Omnicron-ISA.

## 1. Operation Families

### 1.1 Scope Family

```text
SCOPE_PACK    — pack FS/GS/RS/US into Scope4
SCOPE_UNPACK  — unpack Scope4 into FS/GS/RS/US
```

### 1.2 Integrity Family

```text
H743_ENCODE   — encode Scope4 into Hamming [7,4,3]
H743_CHECK    — check Hamming [7,4,3] syndrome
H743_CORRECT  — correct single-bit error
H743_DECODE   — decode Hamming [7,4,3] to Scope4

M844_ENCODE   — encode Scope4 into Miquel [8,4,4]
M844_CHECK    — check Miquel [8,4,4] syndrome
M844_CORRECT  — correct single-point error
M844_DECODE   — decode Miquel [8,4,4] to Scope4
```

### 1.3 Framing Family

```text
COBS_ENCODE   — COBS encode byte stream
COBS_DECODE   — COBS decode byte stream
```

### 1.4 Continuation Family

```text
CONS_LINK     — create CONS pair
CONS_NEXT     — extract CDR from pair
```

### 1.5 Projection Family

```text
PROJECT_SCOPE — apply projection mask to scope
```

### 1.6 Activation Family

```text
ACTIVATE3     — compute ternary activation
```

## 2. Operation Semantics

### 2.1 SCOPE_PACK

```text
input:  FS, GS, RS, US ∈ {0, 1}
output: Scope4 ∈ GF(2)^4
effect: packs four bits into one byte
```

### 2.2 SCOPE_UNPACK

```text
input:  Scope4 ∈ GF(2)^4
output: FS, GS, RS, US ∈ {0, 1}
effect: extracts four bits from one byte
```

### 2.3 H743_ENCODE

```text
input:  Scope4 ∈ GF(2)^4
output: CompactCell7 ∈ GF(2)^7
effect: encodes scope into Hamming [7,4,3]
```

### 2.4 M844_ENCODE

```text
input:  Scope4 ∈ GF(2)^4
output: MiquelCell8 ∈ GF(2)^8
effect: encodes scope into Miquel [8,4,4]
```

## 3. Opcode Assignment

Opcodes are not yet assigned.

Operations are defined semantically first.

Opcode assignment will be a separate pass.

## 4. Execution Model

```text
deterministic replay
fixed-width execution
bounded state
observer separation
```