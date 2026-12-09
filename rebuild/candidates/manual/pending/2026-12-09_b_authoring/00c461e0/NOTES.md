# 0x00C461E0 CAmbientCube::InterpolateLevel -- B13A run 2 (left working; read this first)

## Lessons that apply
- "DIFFER(162v163)" is NOT a one-byte residue: the /Op v3 build has 11 hunks and a different shape (corner int-copies, 0xC frame).
  There is no single instruction carrying a one-byte difference; the size match is a coincidence.
- Local compile probes are free (lc/lc.py <src> <tag> <leaf> [flags] + lc/cmp.sh <tag>: our listing vs retail, not a grade). Use them.

## What retail does (listing read register by register)
- Corners a2,a6,a0,a4 (then a3,a7,a1,a5) are fld'd into x87 registers and reused (`fsub st(1)` / `fadd st(1)`, `fstp st(0)` pops a0):
  the STOCK-flags pattern for enregistered by-value Lerp params (v3 at stock does exactly this, lc/v3st.txt).
- X is int-copied into the dead `factors` arg slot twice (once per z-face pair), l04 / l15 / bottom are memory homes (fstp, then
  `fsub [m] ; fadd [m]`), l26 / l37 / top stay in registers, Y / Z are read straight from [eax+4] / [eax+8]: the /Op pattern for
  inline by-value params used twice (homed) vs once (substituted), as v3 /Op shows for its `a` param.
- So retail is a hybrid no tried spelling gives: corners behave like stock enregistered values, X and the Y/Z-lerp `a` like /Op homes.
  Frame 0x10 with only [0] and [8] used (pre-push): possibly two 8-byte locals (l0 = {l04,l26}, l1 = {l15,l37}) whose second words
  are forwarded -- unproven.
- Two X homes => two x variables (one per face pair), e.g. a by-value x of a per-face helper; but every helper tried int-copies or
  memory-reads the corners under /Op.

## Run-2 probes (local, not graded): ~80 shapes, best 37 differing listing lines (C5: v3 Lerp + `const float x = factors.X`)
- Lerp param kinds {by value, const&}^3 x {nested, x local, Bilerp(x by value) with 4 corner/x/y kind mixes} under /Op (lc/g, grid.txt).
- Formula spellings (b-a)*t+a, a+t*(b-a), d locals, r += .., a-(a-b)*t (lc/f, gridf.txt); NFractal_CNoise's Lerp(t,a,b) order (lc/t).
- rvalue corners through an inline accessor (R1/R2): still int-copied. 2-float struct lerp (T1/T2): 64+ instructions.
- Stock flags for all of the above: corners / x / l04 all in registers (no homes at all).
- Graded once: r2a (C5 shape, /Op) DIFFER(176v163) 13 hunks -- worse; total grades on record 14.

## Open (for the coordinator)
- Needs the construct that homes X (twice) and the Y/Z-lerp `a` but leaves the corners enregistered. Untried: a per-face loop the
  compiler unrolls, `#pragma optimize("p", ...)` boundaries (only per function, so unlikely), a libpk Lerp/Vector2 header if one turns up.
- The /Op ruling question from run 11 still stands.

# 0x00C461E0 CAmbientCube::InterpolateLevel (run 11, B12B) - not converged, parked

## Identity
- libpk CAmbientCube (eight 0x1C SAmbientApex, m_minDistance at +0x18; CRampedParam m_level at +0xE0).
- Leaf `?InterpolateLevel@CAmbientCube@@QAEXABVC3DVector@@M@Z`, descriptive name from the shared header
  (FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29) + FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29 (libpk/CFader.h).
- Semantics: result = lerp(lerp(lerp(a0,a4,X),lerp(a2,a6,X),Y), lerp(lerp(a1,a5,X),lerp(a3,a7,X),Y), Z);
  m_level.SetTarget(result, 0, time). aN = m_apexes[N].m_minDistance.
- HINTS title (CMatrix::InterpolateViewport) is a stale propagated label. Caller 0x00C36430 binds it as
  ?Init@CAmbientCube@@QAEXJPAX@Z (long, void*): NAME_FIXES.tsv proposal.

## Retail shape (163 bytes)
- sub esp,0x10. X is int-copied (mov edx,[eax]; mov [esp+0x14],edx) TWICE, once per X-lerp pair
  (pair 0/4 + 2/6, then pair 1/5 + 3/7), into the dead `factors` arg slot.
- Corners are fld'd into registers (a2,a6,a0,a4 then a3,a7,a1,a5) and reused via fsub st(1)/fadd st(1).
- lerp(a0,a4,X) and lerp(a1,a5,X) are spilled (fstp [esp] / [esp+0x14]); Y and Z read straight from [eax+4]/[eax+8].
- The int-copy of a float param that a by-value inline parameter gets is what /Op (improve float consistency)
  does in VC7.1; nothing at stock flags copies X.

## Variants (all on the shared header)
| v | form | stock | /Op |
|---|------|-------|-----|
| v1 | Lerp(const float&,const float&,float t), nested | 116 | 169 |
| v2 | explicit locals x, l04..l37, l0, l1 | 126 | 177 |
| v3 | Lerp(float,float,float), nested | 115 | **162** |
| v4 | Lerp(float a,float b,const float& t) | 115 | - |
| v5 | bottom/top face locals, Lerp by value | 112 | - |
| v6 | face locals, const& a,b | 116 | 166 |
| v7 | corner locals a0..a7 + v3 Lerp | - | 201 |
| v8 | Bilerp(const&x4, float x, float y) helper | - | 199 |
All vs retail 163. Best = v3 with /Op, DIFFER(162v163): ours int-copies the corner `a` params (used twice) and
uses a 0xC frame; retail keeps corners in st registers and copies only X.

## Open
- Needs a ruling on whether the libpk TU may build with /Op (no stock flag matches; /Op is the only flag that
  produces retail's X int-copy). Without that, the stock best is 112v163.
- Source-form question left: which spelling gets "x by value used for exactly two X-lerps, corners in st
  registers (not copied, not fsub [mem])". v8 (const& corners) reads corners from memory; v3 copies them.
  Possibly a Lerp whose `a` is a by-value param the compiler keeps in a register, e.g. a different operand order
  ((b-a)*t+a as in NFractal_CNoise.h) or a template Lerp<T>; not tried.
- 14 grades this run.
