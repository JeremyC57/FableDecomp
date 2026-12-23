# Switch for B_STRONG_31B: ~_List_base declared only

File: `rebuild/include/stlport/fable_containers.h`. Macro: `FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY`, off by default. Text against HEAD fa48c665c6.

## 1. New branch
In `template<class _Tp,class _Alloc> class _List_base`, in the chain of destructor forms, directly before the line
`#elif defined(FABLE_RETAIL_CONSOLE_COMMENT_LIST_OWNER_PASS29)`:

```cpp
#elif defined(FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY)
    // Per-TU opt-in (rows 0x00770990 / 0x00770D60, vector<list<CWeaponTrailEntry> >): ~_List_base declared only, so the TU calls its home
    // (0x004DB5BB for list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry>) and emits no copy of it. Unlike FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
    // it leaves the constructor inline, in the form that the constructor opt-ins above select. Define it before the first include of this header.
    ~_List_base();
```

## 2. The two guards
The blocks FABLE_RETAIL_STLP_LIST_BASE_DTOR_NUISYSTEM_CCOMPONENT_SPEED_BODY and FABLE_RETAIL_STLP_LIST_CTHING_POINTER_DTORS_SPEED_BODY each
have one `#if` line that names every form they cannot go with. In both, behind `defined(FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE) ||`, add
` defined(FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY) ||`.

## Line numbers
Five lines are added above `__stl_throw_out_of_range`. Its `abort()` keeps its line for the tests that print it, because `#line 2409` stands before it.
No static assert stands below the new lines.

## Trial (scratch tree with the switch in)
| Row | Change in the row | Result |
|---|---|---|
| 0x00770D60 | FABLE_RETAIL_STLP_LIST_DTOR_DECL_ONLY replaced by the new macro | RELOCATION_MATCH, 112 bytes |
| 0x00770990 | the same, and FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST removed | RELOCATION_MATCH, 260 bytes, flags /O2 /Oy /Gr |

Both call `??1?$_List_base@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@...` instead of `??1?$list@...`, and neither defines it.
Each keeps an own 5-byte `~list` copy. Until the binding of `~list` at 0x004DB5BB leaves reloc_bindings.tsv, a check counts that copy as different from
0x004DB5BB, so the rows themselves are for the kit of 0x004DB5BB, not for B_STRONG_31B.
Trial sources: hdr31b_00770d60.cpp and hdr31b_00770990.cpp in this folder.
