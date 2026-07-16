# MANIFEST — Omnicron-ISA

## Repository Identity

```text
name: omnicron-isa
path: /home/main/omi/omnicron-isa
role: bounded deterministic execution surface
authority: omnicron-canon
inheritance: omi-isa
```

## Component Manifest

### Core Types

| Component | Source | Status |
|---|---|---|
| OmnicronCell | defined | proposed |
| OmnicronIsa | defined | proposed |
| OmnicronVm | defined | proposed |

### Inherited Components

| Component | Source Repo | Source Path | Status |
|---|---|---|---|
| fixed-width types | omi-isa | include/omi_isa.h | implemented |
| test harness | omi-isa | tests/ | implemented |
| execution discipline | omi-isa | src/ | implemented |

### Extended Components

| Component | Base | Extension | Status |
|---|---|---|---|
| Scope4 pack/unpack | new | pack/unpack operations | proposed |
| Hamming743 | new | encode/check/correct/decode | proposed |
| Miquel844 | new | encode/check/correct/decode | proposed |
| COBS | new | encode/decode | proposed |
| CONS | new | link/next | proposed |
| Activation | new | ternary activation | proposed |

## File Manifest

```text
README.md          — repository overview
CHARTER.md         — authority and scope
MANIFEST.md        — this file
AGENTS.md          — agent rules
SPEC.md            — specification
ISA.md             — instruction set
SEMANTICS.md       — semantic definitions
MIGRATION.md       — component migration inventory
TEST_PLAN.md       — test strategy
include/           — public headers
src/               — implementation
tests/             — test suite
vectors/           — conformance vectors
programs/          — test programs
proof/             — proof obligations
_archive/          — historical material
```

## Dependency Chain

```text
omi-canon
    ↓
omi-isa
    ↓
omnicron-canon
    ↓
omnicron-isa
```