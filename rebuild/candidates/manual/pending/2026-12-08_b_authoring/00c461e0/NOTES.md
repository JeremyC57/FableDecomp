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
