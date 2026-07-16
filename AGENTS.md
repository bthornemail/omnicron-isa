# AGENTS — Omnicron-ISA

## What This Repo Is

This is the bounded deterministic execution surface for the Omnicron system.

It executes encoded operations deterministically.

It does not validate, accept, or receipt.

## Repo Structure

- `include/` — public type definitions
- `src/` — implementation
- `tests/` — test suite
- `vectors/` — conformance vectors
- `programs/` — test programs
- `proof/` — proof obligations
- `_archive/` — historical material

## Key Conventions

- Non-authority defaults: execution does not validate
- Deterministic replay: same input produces same output
- Fixed-width execution: bounded operation sizes
- Observer separation: execution and observation are distinct

## Authority Rules

### Non-Authority

```text
execution is not validation
correction is not acceptance
activation is not receipt
projection is not authority
```

### Inherited Authority

```text
OMI-ISA provides the base execution discipline
omnicron-canon provides the extension authority
```

### What to Be Careful About

- Do not treat execution success as validation
- Do not treat correction as acceptance
- Do not treat activation as receipt
- Do not implement transport or connection logic
- Do not implement validation logic (belongs downstream)

## Modifying This Repo

Changes require:

```text
clear authority justification
consistency check with omnicron-canon
verification that non-authority defaults are preserved
```