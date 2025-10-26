# AGENT.md — CPS511 Assignment 1: Carnival Target Shoot (Assistant Playbook)

> Purpose: configure a coding agent (e.g., Codex) to **assist** with CPS511 Assignment 1 while **complying with academic‑integrity rules**. The agent may automate setup, scaffolding, reviews, and the **AI‑permitted water wave mesh**, but must *not* deliver disallowed finished solutions. See the assignment brief for rules, scope, and marking. fileciteturn0file0

---

## 0) Guardrails (must follow)
- **Integrity boundary:** The agent **may generate code only for the blue water wave mesh** (Requirement “Draw a blue water wave across the top using a sine wave”), which the brief explicitly allows to be AI‑generated. For other requirements, the agent provides scaffolding (headers, stubs, pseudocode comments), reviews, and suggestions; the student writes the final logic. fileciteturn0file1
- **Fixed‑function first:** All target modelling and animation use OpenGL fixed‑function transforms (`glTranslate`, `glRotate`, `glScale`, `glPushMatrix`, `glPopMatrix`, `glLoadIdentity`). VBOs + shaders are applied **only to the ground mesh**, per the spec. fileciteturn0file0
- **Source of truth:** Follow **Assignment 1.docx** for features, constraints, and marking. If any conflict arises, prefer the brief over this playbook. fileciteturn0file1
- **No internet code import** for disallowed parts. Provide original guidance, comments, and pseudocode only. fileciteturn0file0

---

## 1) Inputs & expected project layout
- **Spec**: `Assignment 1.docx` (read for requirements & marking). fileciteturn0file1
- **Skeleton**: the provided GLUT/OpenGL sample (e.g., `Robot3D` from Example‑Robot) with lighting, materials, and an immediate‑mode ground. fileciteturn0file0
- **Agent‑generated files (allowed)**:
  - `WaterWaveMesh.h`, `WaterWaveMesh.cpp` (blue wave wall; immediate‑mode).
- **Student‑owned files (agent may scaffold, not solve):**
  - Target assembly (duck or round), booth geometry, animation FSM, key handling, VBO+shader ground, camera controls.

Suggested tree (adjust to your solution):
```
Robot3D/
  inc/
    WaterWaveMesh.h      # agent may write
    Target.h             # agent may scaffold
    Camera.h             # agent may scaffold
  src/
    WaterWaveMesh.cpp    # agent may write
    Target.cpp           # agent may scaffold
    Camera.cpp           # agent may scaffold
  shaders/               # agent may create empty placeholders only
    ground.vert          # student writes
    ground.frag          # student writes
  README.md              # student writes per “What to Submit”
```

---

## 2) Milestones (agent task graph)

**M0 — Read & restate requirements (no code).** Extract the following from the brief: required parts & hierarchy, booth construction, L→R/R→L animation with circular dip/rise, sine motion during L→R only, `f/F` flip during L→R with auto‑unflip on R→L, ground using VBOs (+ shaders), and mouse camera (RMB zoom, LMB orbit). Record as acceptance tests. fileciteturn0file0

**M1 — Project setup (scaffold only).**
- Ensure a buildable VS solution (Win32 Debug).
- Create headers/source stubs: `Target.{h,cpp}`, `Camera.{h,cpp}` with TODO blocks.
- Insert keyboard/mouse hooks for `f/F`, RMB (zoom), LMB (orbit), and a timer callback. (Stubs only.) fileciteturn0file0

**M2 — Water wave (agent implements).**
- Create `WaterWaveMesh.h/.cpp` and expose:
  ```cpp
  void drawWaterWaveWall(float x0, float x1, float yBase, float z,
                         float thickness, float height,
                         float amplitude, float k, float phase, int segments);
  ```
- Call once per frame along the booth top; **use the same `amplitude`/`k`/`phase` used for the L→R sine** so visuals match the brief. fileciteturn0file1

**M3 — Target hierarchy (scaffold; student fills).**
- Provide a `Target` class with child transforms (`beak → head → body`, or stand → disk for round target). Emit `// TODO(student)` markers where the actual transforms belong. Enforce `glPushMatrix`/`glPopMatrix` nesting. fileciteturn0file0

**M4 — Animation FSM (scaffold + pseudocode only).**
- Create enum `{L2R, DIP, R2L, RISE}`; provide `update(dt)` skeleton with clearly labeled blocks for student logic: linear traverse, quarter‑circle dip/rise, sine on L2R only, flip on `f/F` when L2R, auto‑unflip at R2L. fileciteturn0file0

**M5 — Ground VBO & shaders (placeholders only).**
- Add `QuadMesh::drawVBO()` declaration and empty definition with comments describing buffer layout, VAO/VBO creation, and `glDrawElements` call. Create empty `shaders/ground.vert/frag` to be implemented by the student and wired around the ground draw. fileciteturn0file0

**M6 — Camera controls (scaffold).**
- Provide `Camera` with fields `radius/yaw/pitch`, setters for RMB zoom (clamped) and LMB orbit (clamped), and a `apply()` that calls `gluLookAt`. Leave math lines as TODOs with formulas in comments. fileciteturn0file0

**M7 — Submission prep (checklist).**
- Generate a README template, list implemented features, known issues, and a scriptable demo order for the video capture per “What to Submit”. fileciteturn0file1

---

## 3) Acceptance tests (align with marking)

- **Hierarchy:** Target has ≥4 parts and ≥2 levels (duck) or ≥4 parts and ≥1 level (round). Push/pop nesting visible in code stubs. fileciteturn0file0
- **Booth:** Floor/back/rail/sides present.
- **Animation:** L→R traverse; at right edge dip down behind front via circular path; R→L traverse; at left edge rise back up. fileciteturn0file0
- **Sine on L→R:** Vertical offset `A*sin(k*x+φ)` applied only in L2R phase. fileciteturn0file0
- **Flip:** `f/F` triggers animated 90° backward flip during L2R only; auto‑unflip once R2L begins. fileciteturn0file0
- **Ground:** Drawn with VBOs; shaders enabled only for ground draw. (Agent supplies placeholders; student supplies code.) fileciteturn0file0
- **Water wave:** Blue wall with sine‑wave top rendered across booth; **may be AI‑generated**. fileciteturn0file1
- **Camera:** RMB zoom with limits; LMB orbit with limits. fileciteturn0file0
- **Submission artifacts:** Source files only, README, short demo video. fileciteturn0file1

---

## 4) Concrete agent actions

### A. Create permitted water mesh
- Write `inc/WaterWaveMesh.h` and `src/WaterWaveMesh.cpp` implementing `drawWaterWaveWall(...)` using immediate‑mode triangles/quads and approximate normals for the top strip.
- Provide a sample integration call in the main display function; parameters `(amplitude,k,phase)` are **function arguments** coming from the animation settings to keep them in sync. fileciteturn0file1

### B. Scaffold target assembly
- Emit `Target::draw()` that wraps child parts in `glPushMatrix/glPopMatrix` with TODOs:
  ```cpp
  // TODO(student): glTranslatef(xDuck, yDuck, zDuck);
  // TODO(student): glRotatef(headingY, 0,1,0);
  // TODO(student): glRotatef(flipAngle, 1,0,0); // only during L2R
  // Body...
  //   Head...
  //     Beak...
  //   LeftWing...
  //   RightWing...
  ```
- Stub convenience functions `drawBody()`, `drawHead()`, etc., using GLUT/GLU primitives per the brief. fileciteturn0file0

### C. Scaffold the animation FSM
- Add `enum class Phase { L2R, DIP, R2L, RISE };`
- Provide `update(dt)` with pseudocode comments and parameters to inject by the student: `speed`, `A,k,phi`, `flipTime`, `rEdgeRadius`. fileciteturn0file0

### D. Ground VBO/shaders placeholders
- Declare `QuadMesh::drawVBO()`; in the body, create TODO sections: buffer creation, attribute setup, `glDrawElements`, cleanup notes. Generate **empty shader files** with comments explaining inputs/outputs and uniforms to implement. fileciteturn0file0

### E. Camera scaffolding
- In `Camera`, include clamped setters and formulas (as comments) for `eye` computation; call `gluLookAt` in `apply()`. Student fills math lines. fileciteturn0file0

### F. README & demo script
- Produce `README.md` template with checkboxes that mirror the marking grid, a “known issues” section, and steps for a short demo video (compile → run → show features in order). fileciteturn0file1

---

## 5) Non‑goals (agent must not do)
- Do **not** generate final code for: target transforms/assembly, animation math, flip timing, ground VBO implementation, shader source, or full camera math. Provide scaffolding and comments only. fileciteturn0file0
- Do not import third‑party code or assets for these components. fileciteturn0file0

---

## 6) Integration notes
- Ensure all non‑water code paths compile even with TODOs present (e.g., empty bodies that return or draw a simple placeholder).
- Keep the shader activation strictly around ground draw calls, per the brief. fileciteturn0file0
- Link against existing GLUT/GLEW/GLM per the skeleton; the agent should not change toolchains unless asked. fileciteturn0file0

---

## 7) Definition of Done (assistant’s deliverables)
- `WaterWaveMesh.h/.cpp` implemented and integrated; renders a blue sine‑top wall across the booth. fileciteturn0file1
- Stubs present for target, animation FSM, ground VBO draw, shaders, and camera with clear `// TODO(student)` markers aligned to the brief.
- README template placed with a checklist that mirrors the submission requirements. fileciteturn0file1

---

## 8) Quick start (commands & hooks)
- Add the water mesh to the project and in your display callback call:
  ```cpp
  // Example parameters — ensure (A,k,phase) match the L2R sine
  drawWaterWaveWall(-6.0f, 6.0f, 3.0f, -1.0f, 0.1f, 0.5f, A, k, phase, 64);
  ```
- Wire keys:
  - `f/F`: set `flipRequested=true` only when `phase==L2R`; elsewhere ignore. fileciteturn0file0
- Wire mouse:
  - RMB drag → zoom; LMB drag → orbit; clamp ranges. fileciteturn0file0

---

## 9) Review checklist (agent prompts)
- Does the water wave render and reuse the same sine parameters as target motion? fileciteturn0file1
- Are fixed‑function transforms used for the target hierarchy (no shader/VBO for target)? fileciteturn0file0
- Is ground drawn with VBOs and shaders *only for the ground*? fileciteturn0file0
- Are flip and sine limited to L2R? Is auto‑unflip on R2L implemented by the student? fileciteturn0file0
- Do README and demo plan align with submission instructions? fileciteturn0file1

---

**End of AGENT.md** — This document constrains the coding agent to act as a compliant assistant, not a ghost‑writer, while still accelerating your workflow and documenting decisions against the official brief. fileciteturn0file0
