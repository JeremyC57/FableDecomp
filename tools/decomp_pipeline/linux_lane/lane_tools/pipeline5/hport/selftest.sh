#!/bin/bash
# hport/selftest.sh : the safety rules of the binder declaration port (brebind.plan) and of hport's refusal list. No compiler, no tree
# edit: constructed row sources in a temporary directory, parsed with libclang (FABLE_PYLIB / FABLE_LIBCLANG as for brebind.py).
#  (1) a member stand-in call is rebound to the PDB member through the class the row itself declares (no shared header): the callee
#      becomes reinterpret_cast<Q*>(obj)->Q::M and the declaration lands in the row's bodiless class;
#  (2) the class has a shared header the row does not include: nothing is declared locally (needs_shared_header_include);
#  (3) the row carries its own model of a class that has a shared header: no declaration is added to it (local_model_of_a_header_class);
#  (4) a virtual never enters a shared header through the binder path (virtual_optin_refused);
#  (5) a stand-in the row itself defines is left (standin_has_a_body_in_the_row);
#  (6) hport's fixed refusal list is the published one;
#  (7) a __int64 argument passed to the PDB member's unsigned __int64 parameter is a scalar conversion, not a by-value class.
source "$(dirname "$0")/../p5env.sh"; cd "$FABLE_ROOT" || exit 1
export P5DIR
python3 - <<'P'
import os, sys, tempfile, re
sys.dont_write_bytecode = True
H = os.environ['P5DIR'] + '/hport'; sys.path.insert(0, H); import brebind as B
import atexit, shutil
ok = True; tmp = tempfile.mkdtemp(prefix='hport_selftest_'); atexit.register(shutil.rmtree, tmp, True)
def case(label, text, pairs, expect, why=''):
    global ok
    p = tmp + '/row_00000001.cpp'; open(p, 'w', newline='').write(text)
    try: new, info = B.plan(p, pairs, '00000002'); r = ('PLAN', new)
    except B.Left as e: r = ('LEFT', e.reason)
    good = r[0] == expect and why in r[1]; ok &= good
    print('%s %s -> %s %s' % ('ok  ' if good else 'FAIL', label, r[0], r[1][:90] if r[0] == "LEFT" else r[1].splitlines()[-1][:120]))
row = 'struct SThing { int a; };\nint __fastcall Standin_00000002(SThing* self);\nint __fastcall Caller(SThing* t) { return Standin_00000002(t) + 1; }\n'
case('1 member rebind, class without a shared header', row, [('?Standin_00000002@@YIHPAUSThing@@@Z', '?GetHportSelftestValue@CHportSelftestNoHeader@@QAEHXZ')],
     'PLAN', 'reinterpret_cast<CHportSelftestNoHeader*>((t))->CHportSelftestNoHeader::GetHportSelftestValue()')
case('2 class with a shared header, not included', row, [('?Standin_00000002@@YIHPAUSThing@@@Z', '?HportSelftestNoSuchMember@CThing@@QAEHXZ')], 'LEFT', 'needs_shared_header_include')
row3 = 'class CThing { public: int a; };\nstruct SThing { int a; };\nint __fastcall Standin_00000002(SThing* self);\nint __fastcall Caller(SThing* t) { return Standin_00000002(t) + 1; }\n'
case('3 local model of a header class', row3, [('?Standin_00000002@@YIHPAUSThing@@@Z', '?HportSelftestNoSuchMember@CThing@@QAEHXZ')], 'LEFT', 'local_model_of_a_header_class')
row4 = '#include "engine/CBaseObject.h"\nstruct SThing { int a; };\nint __fastcall Standin_00000002(SThing* self);\nint __fastcall Caller(SThing* t) { return Standin_00000002(t) + 1; }\n'
case('4 virtual into a shared header', row4, [('?Standin_00000002@@YIHPAUSThing@@@Z', '?HportSelftestNoSuchVirtual@CBaseObject@@UAEHXZ')], 'LEFT', 'virtual_optin_refused')
row5 = 'struct SThing { int a; };\nint __fastcall Standin_00000002(SThing* self) { return self->a; }\nint __fastcall Caller(SThing* t) { return Standin_00000002(t) + 1; }\n'
case('5 stand-in with a body in the row', row5, [('?Standin_00000002@@YIHPAUSThing@@@Z', '?GetHportSelftestValue@CHportSelftestNoHeader@@QAEHXZ')], 'LEFT', 'standin_has_a_body_in_the_row')
row7 = 'struct SMgr { int GetIt(__int64 uid); };\nint __fastcall Caller(SMgr* m, __int64 u) { return m->GetIt(u) + 1; }\n'
case('7 __int64 argument to an unsigned __int64 parameter', row7, [('?GetIt@SMgr@@QAEH_J@Z', '?GetHportSelftestValue@CHportSelftestNoHeader@@QAEH_K@Z')],
     'PLAN', '(unsigned __int64)(u)')
doc = open(H + '/hport.py').read().split('"""')[1]
got = re.findall(r"^  (\w+)  +\S", doc, re.M); want = ['held', 'template_T_unproven', 'name_evidence_too_thin', 'data_record', 'reserved_or_in_flight', 'name_conflict', 'edit_kind_not_ruled']
good = [g for g in got if g in want] == want; ok &= good; print('%s 6 refusal list %s' % ('ok  ' if good else 'FAIL', got))
print('HPORT_SELFTEST_PASS' if ok else 'HPORT_SELFTEST_FAIL'); sys.exit(0 if ok else 1)
P
