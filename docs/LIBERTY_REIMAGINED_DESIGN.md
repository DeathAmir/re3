# Liberty Reimagined

## Project direction

Liberty Reimagined is a story-and-gameplay expansion built on the existing re3 codebase. It keeps Liberty City and the readable, immediate feel of classic third-person action games. It is not a total conversion: the existing renderer, platform layer, streaming, collision, audio, input, and much of the original gameplay foundation remain the technical base.

The project must remain an optional, clearly isolated layer. Original-game behavior should remain selectable wherever practical, and custom behavior must not be mixed into reversed functions in a way that obscures their provenance.

## Creative brief

- **World:** Liberty City. Preserve its recognizable island structure and classic urban-crime atmosphere. New locations and environmental changes are additive and must not silently replace required original assets.
- **Play style:** classic third-person action-adventure: direct controls, readable combat, memorable missions, vehicle-focused traversal, compact mission beats, and a strong sense of place.
- **Scope:** engine-level extension. Retain the re3 engine and selectively replace or extend mission flow, player progression, combat/vehicle behavior, NPC reactions, and presentation.
- **Story:** new original campaign, cast, dialogue, mission objectives, and faction relationships. Do not reuse GTA III's protected dialogue, characters, soundtrack, logos, or proprietary assets in newly authored material.
- **Compatibility:** original campaign and baseline gameplay should remain available as a legacy mode during development. New campaign data should be separate from original mission scripts and save data until a deliberate migration strategy exists.

## Narrative concept: The Quiet Ledger

A small-time courier returns to Liberty City after a failed job leaves him holding a ledger that connects several neighborhood crews, corrupt contractors, and city officials. The ledger is valuable because it records favors and debts rather than simply money. Every faction wants to control what becomes public, and the player must decide which relationships to exploit, protect, or burn.

The campaign is grounded and street-level. The player is not an unstoppable action hero: reputation, access to safehouses, vehicle availability, and the willingness of contacts to cooperate emerge from mission choices. The story is original and intentionally avoids recreating the plot or cast of GTA III.

### Campaign pillars

1. **Trust is currency:** choices change which contacts answer, which jobs appear, and who provides help.
2. **Jobs have consequences:** loud, violent solutions can close future options; quiet or negotiated solutions may cost time, money, or favors.
3. **The city remembers locally:** witnesses, district pressure, and faction hostility should be scoped and data-driven rather than simulated as an expensive city-wide life simulation.
4. **Classic pacing:** missions remain focused and legible, with short setup, clear objective, escalating complication, and a memorable exit.

## Gameplay design

### Core loop

Receive a lead from a contact, prepare through a vehicle/equipment choice, travel through Liberty City, complete an objective using driving, combat, stealth-lite, or negotiation, then deal with the resulting heat and relationship changes. The outcome unlocks or closes leads and changes the next preparation decision.

### Systems to extend

- **Mission framework:** data-driven mission definitions and explicit mission states; preserve the existing script engine as the compatibility path.
- **Contacts and reputation:** a small set of faction/contact values with bounded ranges and transparent consequences.
- **Police pressure:** retain the recognizable wanted-level loop, while adding mission-aware escalation and cooldown rules only behind the new campaign mode.
- **Vehicles:** improve consistency and feedback without turning handling into a simulation; tune per vehicle class and preserve classic arcade readability.
- **Combat:** improve target feedback, weapon response, and encounter pacing without adding complex cover-shooter dependencies.
- **NPC reactions:** local witness/alert states and faction response hooks; avoid expensive global behavior.
- **Save data:** versioned campaign state, isolated from legacy saves, with defensive loading and defaults for missing fields.

## Technical architecture

1. Keep the upstream/reversed engine code recognizable.
2. Put new behavior behind a dedicated compile-time feature boundary and runtime campaign selection where practical.
3. Prefer additive modules under a clearly named project namespace/directory over invasive edits to reversed code.
4. Define narrow interfaces for mission state, contacts, reputation, and campaign persistence.
5. Keep authored campaign data separate from engine code and proprietary game assets.
6. Do not change global pool sizes, save structures, physics constants, or original mission behavior without a measured need and regression test.
7. Keep Windows x86 and x64 CI builds green before expanding platform scope.

## Delivery phases

### Phase 0 — Baseline and safety
- Record the current master commit and supported build matrix.
- Verify existing CI before feature work.
- Identify the exact mission/script loading path, save serialization path, and runtime configuration path.
- Add a design/architecture document and feature boundary proposal.

### Phase 1 — Vertical slice
- Add a disabled-by-default campaign feature boundary.
- Implement a small campaign-state model and versioned persistence without changing legacy saves.
- Implement one original contact and one short mission using the existing mission/script infrastructure where possible.
- Add deterministic tests for state transitions and save/load defaults.

### Phase 2 — Playable campaign foundation
- Add contact/reputation progression and mission unlock conditions.
- Add mission-aware police pressure and local witness reactions.
- Add mission restart/failure/reward handling and basic campaign UI feedback.

### Phase 3 — Content and polish
- Build the original campaign mission by mission.
- Tune vehicle/combat changes with in-game playtesting.
- Add accessibility, controller, resolution, and save migration checks.

## Acceptance criteria

- The unmodified/legacy campaign path still builds and can be selected.
- New campaign behavior is disabled by default until the vertical slice is validated.
- Legacy save files are not overwritten or reinterpreted by the new campaign system.
- New campaign save files include a schema version and tolerate missing optional fields.
- Windows x86 and x64 CI pass for each engine change.
- Every gameplay change has a reproducible test case and is verified in-game with legally obtained game assets before being called complete.
- No proprietary game assets, dialogue, music, or branding are added to the repository.

## Known constraints and open engineering questions

The repository README states that re3 requires PC GTA III game assets and describes the code as intended for educational, documentation, and modding purposes; it does not present a conventional permissive project license. Distribution and licensing must therefore be reviewed before any public release or commercial use.

The current README also lists high-frame-rate physics as unfinished. This should be audited early, but any change must preserve the classic handling target and be validated against a fixed baseline.

This document defines the direction, not a claim that the campaign or new systems have already been implemented.