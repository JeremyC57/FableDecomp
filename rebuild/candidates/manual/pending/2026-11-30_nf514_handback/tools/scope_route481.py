#!/usr/bin/env python3
"""scope_route481.py <out dir> [rows...]: NF481's made-up-scope rename route as a standalone step (for NF480 and later agents).
A callee the row declares in a made-up scope (a free function, a function in a made-up namespace such as `NFactory<va>::`, or a member
of a stand-in class such as `X_Methods` / `_Retail` / `_Calls`) is moved to its proven PDB scope:
  FREE   -> P's prototype in P's namespaces, callee requalified;
  STATIC -> a static member of the PDB class (bodiless `class Q { ...: static ...; };`, r3), callee `Q::M`;
  MEMBER -> the PDB member on a bodiless class, call `reinterpret_cast<Q*>(obj)->M(...)` (`Q::M` when P is virtual; qualified implicit-
            this calls `S::M()` become `reinterpret_cast<Q*>(this)->Q::M()`); a one-argument __fastcall stand-in passing the object is
            rewritten to the thiscall member (objgate decides: a tail-call `jmp` stand-in often DIFFERs by one byte, NF481 b4).
  Q already declared by an included header -> requalify only; Q modelled in the row -> the PDB member is added at the end of that model.
  Protected / private P gets q1 friend lines. Arguments / results are adapted (T*<->T&, int->enum with engine/<E>.h, class casts).
It does NOT unwrap a made-up namespace around the row's OWN models (FableCopy_<va>::CCharString, N<va>::CWideString): those are
local models of shared-header classes and stay residue (header port, r450b). Prerequisites (tools/fullspell481.py, classify481.py,
ast481.py) and outputs as data_route481.py (classified.tsv, ast_all2.jsonl). Gate every row; nothing is accepted on text alone."""
import os, sys, subprocess
here = os.path.dirname(os.path.abspath(__file__))
sys.exit(subprocess.run([sys.executable, here + '/gen481.py'] + sys.argv[1:], env=dict(os.environ, GEN481_MODES='FREE,STATIC,MEMBER')).returncode)
