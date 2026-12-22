# YardBot — AI collaboration instructions

These repository-wide instructions apply to coding agents and other assistants working on YardBot. The project owner makes final product and architectural decisions.

## Before starting a task

- Read README.md, docs/project_status.md and the relevant parts of docs/architecture.md, docs/roadmap.md, docs/hardware.md and docs/decisions/.
- Inspect the actual code, Git branch, working tree and relevant issues/PRs. Do not assume the status document includes uncommitted or unpublished work.
- Use the repository as the shared, versioned project context; do not rely on private chat history for decisions that others need.
- Respect the current v0.1 scope and mandatory safety rules. Keep proposals separate from approved requirements.

## During implementation

- Preserve existing architecture and interfaces unless the task explicitly changes them. Isolate STM32-specific code from application logic and keep runtime behavior non-blocking and safe.
- For meaningful changes, keep the relevant documentation in sync with actual behavior, interfaces, constraints and acceptance criteria. Update existing documentation rather than duplicating it.
- For a significant architectural decision or trade-off, create or update an ADR in docs/decisions/ using its template. Mark it Proposed until approved by the project owner. Do not silently supersede an accepted decision.
- Preserve unrelated working-tree changes and avoid committing secrets, private conversations, or personal information. This repository is public.

## Shared context and handoff

Maintain docs/project_status.md as a concise, living handoff for ChatGPT, Codex and the project owner:

- Update the active task, current progress, important implementation details, affected modules/files, remaining work and blockers whenever they materially change.
- For substantial tasks, record context at the start and at meaningful checkpoints, especially before handing off incomplete work. Record alternatives or rationale in an ADR only when they are important beyond the task.
- At the end of a meaningful implementation, record what actually changed, verification performed (commands/results or links), what remains unverified, and the next actionable step.
- Link to issues, PRs, commits and detailed documentation when available. Distinguish planned, implemented, tested on host, and physically validated behavior.
- Small edits do not need a status update unless they change the next action, a decision, or an important constraint. No transcript or per-message log is required.
- Include relevant documentation changes in the same branch/PR as the implementation where practical. Never push, merge, or switch branches solely for synchronization without the owner's authorization or established workflow.
- ChatGPT can read published GitHub content; local-only files, private sessions, and unpushed changes are not automatically shared. Identify the relevant branch/PR when handing off work that has not reached main.

## Completion

Before reporting a task complete, check relevant tests/builds, update documentation as needed, and explicitly report failures or tests not run. Never mark hardware as validated without actual bench evidence. Safety constraints apply in every operating and development mode.
