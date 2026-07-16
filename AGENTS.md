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

### Legacy Exclusion

The legacy or experimental `omnicron` repository is outside the
current build boundary.

Agents MUST NOT:

- import files from `/home/main/omi/omnicron`
- import files from `/root/omnicron`
- depend on its Makefile targets
- reuse its WordNet or Prolog graph pipeline
- reuse its legacy OMI-Lisp parser surface
- reuse its emulator or Guix configuration
- treat its documentation as Omnicron canon
- restore its implementation into any new Omnicron repository

Material from that repository may be reconsidered only through a
separate, explicitly authorized classification and provenance pass.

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