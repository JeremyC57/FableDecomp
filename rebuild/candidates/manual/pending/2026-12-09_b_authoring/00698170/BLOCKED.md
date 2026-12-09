# 0x00698170 CGameCameraManager::IsVolumeInViewingFrustrum -- BLOCKED (B13B run 2)

Class: scheduler tie, cause unproven (candidate `compile_order` / object-mode; not demonstrated).
Best: DIFFER(693v693), 10 hunks, all inside one scheduling region (0x00698295..0x006982CF, the first
IsPosInViewingFrustrum call). Everything else, incl. the three later calls with the same instruction mix, is byte-equal.

## The residue
Retail: `fld perp.X ; fmul radius ; mov esi,[origin] ; fld perp.Y ; mov ebp,[fov] ; fmul ; push ebp ; ...`
Ours:   `fld perp.X ; mov esi,[origin] ; fmul radius ; mov ebp,[fov] ; fld perp.Y ; push ebp ; fmul ; ...`
Every integer op of the region (mov esi, mov ebp, push, lea, add edi,78h) issues one slot earlier in ours; same
instructions, same registers, same frame. Only this first call hoists origin -> esi and fov -> ebp, which is
where the shift starts.

## Run 2 grades (5, fg.py; all give exactly the same 10 hunks)
- b0: prior best (codex pass24) unchanged.
- v1: FableWin 0x022038E0 source spelling: GetCamera().GetFOV(), GetCameraMode()->GetPosition() / ->GetObservedPos(),
  fabs (?fabs@@YAMM@Z), perp.Cross(line), GetCameraTools().IsPosInViewingFrustrum (overlay opt-in
  FABLE_RETAIL_CGAMECAMERAMANAGER_CONST_ACCESSORS: FableWin's const accessors). Neutral, but it is the evidenced spelling.
- v2: v1 + FableWin's assignment-body ctors (ORIGINAL_COMPONENT_CTOR 0x018A0BE0, ORIGINAL_COPY_FORMAL 0x018BFF40).
- v3: v1 body on the landed same-TU sibling 0x00697F80 (Is2DAreaInViewingFrustrum) define/include set.
- v4 (diagnostic): v1 + C3DVECTOR_CTOR_FORCEINLINE: the inline-expansion path of the only plain-inline helpers in the region
  does not move the residue.
On record before run 2: 23 grades (codex pass24 + egod e08): grouping / named-result / Initialise operator forms,
paren tuples, `perp * radius + origin`, declaration placement, dead-local ruler: same residue or worse.

## Hypotheses left (need tooling, not more source spellings)
1. c2 list-scheduler priority tie between `mov esi,[origin]` and the dependent `fmul` that depends on TU state (compile
   order of the TU's functions, object mode); regrade in object mode.
2. A /G option for this TU (scheduler model); the one same-TU sibling inspected, 0x00697F80 Is2DAreaInViewingFrustrum, landed with
   stock flags (no Flags line), so unlikely but not excluded.
3. Trace the scheduler (c2 hooks as row 0x00671600) on the region to see which priority decides the first int op.

Best source: r2/v1.cpp (FableWin spelling; needs hdr/ overlay) -- equivalent in bytes to differ/00698170.cpp (b0).
