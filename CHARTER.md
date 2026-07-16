# CHARTER — Omnicron-ISA

## Purpose

This document defines the authority, scope, and boundaries of the Omnicron-ISA repository.

## Authority

Omnicron-ISA is an execution surface.

It inherits from OMI-ISA and extends it with encoded operations.

It does not validate.
It does not accept state.
It does not receipt.

## Scope

### What This Repo Owns

```text
Scope4 pack/unpack
Hamming [7,4,3] encode/check/correct/decode
Miquel [8,4,4] encode/check/correct/decode
COBS encode/decode
CONS link/next
Projection operations
Ternary activation
```

### What This Repo Inherits

```text
fixed-width execution discipline
deterministic replay
bounded state
observer separation
test harness patterns
receipt separation
```

### What This Repo Extends

```text
encoded cell operations
COBS framing operations
Miquel syndrome operations
projection and activation operations
```

### What This Repo Explicitly Does Not Do

```text
does not validate
does not accept state
does not receipt
does not implement transport
does not implement connection logic
```

## Boundaries

```text
execution is not validation
correction is not acceptance
activation is not receipt
projection is not authority
```

## Amendment Process

Changes to this charter require:

```text
clear authority justification
consistency check with omnicron-canon
verification that non-authority defaults are preserved
```