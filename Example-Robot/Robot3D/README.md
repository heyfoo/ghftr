# CPS511 Assignment 1 — Carnival Target Shoot

This template mirrors the submission expectations described in the brief. Replace the
placeholder text with your own notes as you implement the project.

## Build & Run
- [ ] Project builds in **Win32 Debug** configuration.
- [ ] All external assets referenced in `data/` are included.
- [ ] `README.md` updated with any toolchain changes.

## Feature Checklist
### Booth & Environment
- [ ] Ground rendered via VBO + shaders (fixed-function for all other geometry).
- [ ] Booth structure includes floor, back wall, side panels, and front rail.
- [ ] Blue sine wave wall spans the booth roof and shares sine parameters with the target.

### Target Hierarchy & Animation
- [ ] Duck target includes body, head, beak, wings, and stand with proper push/pop nesting.
- [ ] Target traverses L→R, dips, traverses R→L, and rises per the circular path requirement.
- [ ] Vertical sine motion applied only during L→R phase.
- [ ] `f/F` triggers a backward flip during L→R; auto-unflip when the target heads R→L.

### Camera & Input
- [ ] RMB drag zooms with clamped radius.
- [ ] LMB drag orbits with clamped yaw/pitch.
- [ ] Keyboard shortcuts documented in this file.

## Known Issues
List anything that does not work as intended or shortcuts taken for the submission.

- _Example:_ "Flip animation eases in too slowly; needs tuning."

## Demo Script
Outline the order of actions for the submission video. Aim for a 60–90 second run-through.

1. Launch application; briefly show booth layout.
2. Demonstrate camera orbit/zoom controls.
3. Run target animation through one full L→R→dip→R→rise cycle.
4. Trigger the flip during L→R to highlight the shared sine motion and water wall.
5. Close with a zoomed-out view of the entire booth.

## Attributions
Document any references, tutorials, or inspiration (allowed within academic integrity rules).

- _Example:_ "Wave motion inspired by course lecture slides (Week 3)."
