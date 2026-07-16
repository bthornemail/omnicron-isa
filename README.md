# Omnicron-ISA

Bounded deterministic execution surface for Omnicron encoded operations.

## Role

Omnicron-ISA deterministically executes encoded operations.

Execution is not validation.
Correction is not acceptance.
Activation is not receipt.

## Inheritance

```text
omi-isa
    ↓
omnicron-isa
```

Inherited from OMI-ISA:

```text
fixed-width execution
deterministic replay
bounded state
observer separation
tests as executable witnesses
validation outside ordinary execution
receipt authority downstream
```

## Semantic Operation Families

```text
Scope       — pack/unpack FS/GS/RS/US
Integrity   — Hamming [7,4,3] encode/check/correct/decode
            — Miquel [8,4,4] encode/check/correct/decode
Framing     — COBS encode/decode
Continuation — CONS link/next
Projection  — scope projection
Activation  — ternary activation
```

## Repository Structure

```
omnicron-isa/
├── README.md
├── CHARTER.md
├── MANIFEST.md
├── AGENTS.md
├── SPEC.md
├── ISA.md
├── SEMANTICS.md
├── MIGRATION.md
├── TEST_PLAN.md
├── include/
├── src/
├── tests/
├── vectors/
├── programs/
├── proof/
└── _archive/
```

## Canonical Lock

```text
Omnicron-ISA deterministically executes encoded operations.

Execution is not validation.
Correction is not acceptance.
Activation is not receipt.

Deterministic replay is mandatory.
Fixed-width execution is mandatory.
Non-authority defaults are mandatory.
```