# ADR-001 — Separate control authority from system state

- **Status:** Proposed (not approved for implementation)
- **Date:** 2026-12-22
- **Related:** [v0.1 architecture](../architecture.md), [roadmap](../roadmap.md)

## Context

The design discussion raised a conflict around DEV/NORMAL modes: developer access to devices and the authority to control robot behavior are different concerns. The current architecture already defines Boot, Idle, Running and Fault as system states.

The robot should eventually accept manual commands and autonomous scenarios, with higher-level AI and voice input in later versions.

## Options considered

1. Keep DEV/NORMAL as a single mode axis. Simple initially, but conflates diagnostics with control authority.
2. Use Manual/Auto as a separate control-authority axis; model developer diagnostics separately if needed.
3. Defer the control-authority abstraction until more than one command source exists, keeping the current system state model.

## Proposed decision

Explore option 2 without changing existing accepted requirements yet.

- System state: Boot, Idle, Running, Fault (existing lifecycle/safety concept).
- Control authority: Manual (operator-issued commands) or Auto (scenario/planner-issued commands).
- Developer/diagnostic capabilities, if required, remain a separate concern rather than an alternative to Manual/Auto.
- Manual operation may expose safe device controls (for example auxiliary LEDs). Safety-critical state indication must not be misleading or overridden.
- Future voice input may produce either an explicit manual command or a high-level goal for an autonomous planner. Voice is an input mechanism, not a third control-authority mode. Voice/AI implementation is outside v0.1.

All commands must pass through the same safety gates. Fault, emergency stop, hardware motor disable and watchdog requirements take priority over Manual/Auto and diagnostics. Mode transitions must not enable motion unexpectedly.

## Consequences

Separating lifecycle state, command authority and diagnostics avoids a combinatorial state model and supports later input mechanisms. It introduces a need for command arbitration, ownership and safe transitions. The exact API, startup defaults and override policy remain undecided.

## Validation and follow-up

- Review current firmware and decide whether v0.1 needs both authority modes or only an extension point.
- Define allowed transitions, command arbitration, safe startup defaults, timeout behavior and handling of commands during Boot/Fault.
- Define which LEDs/devices are operator-controllable and which are reserved for safety/status indication.
- Add host tests and hardware acceptance checks for authority changes and safety precedence if the proposal is accepted.
- Obtain owner approval before altering architecture.md, roadmap.md or implementation.
