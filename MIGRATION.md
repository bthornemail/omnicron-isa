# MIGRATION — Omnicron-ISA

## Component Migration Inventory

This document tracks every component migrated from OMI-ISA to Omnicron-ISA.

## Migration Policy

Every ported component must carry provenance:

```yaml
component:
  source_repo: <source>
  source_path: <path>
  source_commit: <commit>
  target_repo: omnicron-isa
  target_path: <path>

migration:
  mode: inherited | wrapped | extended | rewritten | excluded
  preserves: <list of preserved behaviors>
  adds: <list of added behaviors>

status:
  source: <implemented | defined_model | proposed>
  target: <implemented | defined_model | proposed>
```

## Migration Modes

```text
inherited  — copied without change
wrapped    — copied with access control or indirection
extended   — copied and augmented with new fields or behavior
rewritten  — completely rewritten
excluded   — explicitly not ported
```

## Component Inventory

### 1. Fixed-Width Types

```yaml
component_id: omi-isa.fixed-width
source:
  repository: omi-isa
  path: include/omi_isa.h
  commit: TBD

target:
  repository: omnicron-isa
  path: include/omnicron_isa.h

migration:
  mode: inherited
  preserves:
    - fixed-width execution
    - deterministic replay
  adds: []

status:
  source: implemented
  target: proposed
```

### 2. Test Harness

```yaml
component_id: omi-isa.test-harness
source:
  repository: omi-isa
  path: tests/
  commit: TBD

target:
  repository: omnicron-isa
  path: tests/

migration:
  mode: wrapped
  preserves:
    - test framework pattern
    - executable witness discipline
  adds:
    - encoded operation tests

status:
  source: implemented
  target: proposed
```

### 3. Execution Discipline

```yaml
component_id: omi-isa.execution
source:
  repository: omi-isa
  path: src/
  commit: TBD

target:
  repository: omnicron-isa
  path: src/

migration:
  mode: inherited
  preserves:
    - deterministic stepping
    - bounded state
    - observer separation
  adds: []

status:
  source: implemented
  target: proposed
```

## New Components

### 4. Scope4 Operations

```yaml
component_id: omnicron-isa.scope4
source:
  repository: new
  path: include/omnicron_isa.h

target:
  repository: omnicron-isa
  path: include/omnicron_isa.h

migration:
  mode: new
  preserves: []
  adds:
    - SCOPE_PACK
    - SCOPE_UNPACK

status:
  source: N/A
  target: proposed
```

### 5. Hamming [7,4,3] Operations

```yaml
component_id: omnicron-isa.hamming743
source:
  repository: new
  path: include/omnicron_isa.h

target:
  repository: omnicron-isa
  path: include/omnicron_isa.h

migration:
  mode: new
  preserves: []
  adds:
    - H743_ENCODE
    - H743_CHECK
    - H743_CORRECT
    - H743_DECODE

status:
  source: N/A
  target: proposed
```

### 6. Miquel [8,4,4] Operations

```yaml
component_id: omnicron-isa.miquel844
source:
  repository: new
  path: include/omnicron_isa.h

target:
  repository: omnicron-isa
  path: include/omnicron_isa.h

migration:
  mode: new
  preserves: []
  adds:
    - M844_ENCODE
    - M844_CHECK
    - M844_CORRECT
    - M844_DECODE

status:
  source: N/A
  target: proposed
```

### 7. COBS Operations

```yaml
component_id: omnicron-isa.cobs
source:
  repository: new
  path: include/omnicron_isa.h

target:
  repository: omnicron-isa
  path: include/omnicron_isa.h

migration:
  mode: new
  preserves: []
  adds:
    - COBS_ENCODE
    - COBS_DECODE

status:
  source: N/A
  target: proposed
```

### 8. CONS Operations

```yaml
component_id: omnicron-isa.cons
source:
  repository: new
  path: include/omnicron_isa.h

target:
  repository: omnicron-isa
  path: include/omnicron_isa.h

migration:
  mode: new
  preserves: []
  adds:
    - CONS_LINK
    - CONS_NEXT

status:
  source: N/A
  target: proposed
```

### 9. Activation Operations

```yaml
component_id: omnicron-isa.activation
source:
  repository: new
  path: include/omnicron_isa.h

target:
  repository: omnicron-isa
  path: include/omnicron_isa.h

migration:
  mode: new
  preserves: []
  adds:
    - ACTIVATE3

status:
  source: N/A
  target: proposed
```

## Excluded Components

```text
transport logic  — belongs in separate module
connection handling — not part of execution surface
validation logic — belongs downstream
receipt logic — belongs downstream
```

## Excluded Sources

```yaml
excluded_sources:
  - path: /home/main/omi/omnicron
    reason: inactive experimental repository; not part of current extension
  - path: /root/omnicron
    reason: legacy external tree; not part of current extension
```