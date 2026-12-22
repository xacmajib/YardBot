# YardBot — project status and handoff

Last reviewed: 2026-12-22
Baseline: main at [83e2256](https://github.com/xacmajib/YardBot/commit/83e2256ff664abc07fa9234b5cd3bd9dc0536aef), before the shared-context documentation change.

This document is a concise, mutable handoff, not a replacement for the roadmap, architecture, ADRs or Git history. Update it at meaningful checkpoints according to [AGENTS.md](../AGENTS.md).

## Current version and scope

- v0.1: single NUCLEO-F446RE, embedded C++, two encoder motors, status LED, simple sensors and fail-safe stopping.
- Camera, Raspberry Pi, wireless connectivity and ROS 2 are intentionally deferred.
- Specifications: [architecture](architecture.md), [roadmap](roadmap.md), [hardware](hardware.md), [decisions](decisions/README.md).

## Confirmed repository progress

| Area | Status | Evidence / remaining verification |
|---|---|---|
| v0.1 architecture and roadmap | Documented | See architecture.md and roadmap.md. |
| Hardware design | Selected baseline; purchasing and validation open | See hardware.md; the motor-power refinement still needs acceptance. |
| Firmware and LED behavior | Implementation present in main | [PR #14](https://github.com/xacmajib/YardBot/pull/14) merged LED interval/state handling. The merge diff shows StatusLedPattern, ILedController mode/update methods, Stm32LedController and Robot state transitions. |
| Stage 1/2 acceptance | Not fully verified in this handoff | Build, host-test results, flashing/debugging and physical LED acceptance have not been independently checked here. |
| Motors, encoders, sensors and final safety acceptance | Not assessed in this handoff | Do not infer implementation or bench validation from roadmap entries. |

## Current task / next implementation context

- Active confirmed task: shared ChatGPT/Codex project context and documentation workflow.
- Recent implementation: non-blocking LED behavior associated with Boot, Idle, Running and Fault. Review existing firmware and Stage 2 acceptance checks before changing it.
- Open design discussion: separate control authority (Manual/Auto) from lifecycle/system state and developer diagnostics; see [ADR-001](decisions/ADR-001-operation-modes.md). Proposal only; no implementation is authorized by this record.
- Next engineering step: reconcile Stage 1/2 acceptance with actual build/test/bench results and current working branch; select the next implementation task with the owner.
- Local Codex changes, current local task and hardware test results are not visible in this snapshot. Codex should fill in the current handoff when available.

## Open decisions and blockers

- Manual/Auto semantics, transition rules, and whether to retain a separate developer/diagnostic configuration.
- Motor-power architecture refinement and unresolved purchasing gates in hardware.md.
- Physical validation and missing verification evidence noted above.

## Handoff fields (update in place)

When taking on a substantive task, replace this block with the current context; keep it short and factual.

- **Task / issue / PR:**
- **Branch and status:** planned / in progress / blocked / implemented / verified
- **Goal and acceptance criteria:**
- **Implementation progress and affected files:**
- **Important constraints or decisions (ADR links):**
- **Verification performed and results:**
- **Not verified / blockers:**
- **Next action:**

For parallel tasks, use separate small subsections rather than overwriting another active task. Archive durable decisions in ADRs and use Git/PR history for completed implementation details.
