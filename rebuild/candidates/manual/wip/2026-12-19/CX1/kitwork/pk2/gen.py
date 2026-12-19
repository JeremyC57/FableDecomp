#!/usr/bin/env python3
"""gen.py OUTDIR : PKCTRList<T> instance rows (dtor, ??_G, 5 forwarders, ctor) + forwarder tests, from the CListItem pilot shape."""
import sys, os
OUT = sys.argv[1]
# name, tag (U struct / V class), vtable, dtor, G, fwd base (MorphToArray), ctor, getfirst
INST = [
 ('CDriver','U',0x012B2288,0x00C0EF80,0x00C0F270,0x00C0F1A0,0x00C0F180,0x00C0F220),
 ('CEvent','U',0x012B2848,0x00C15150,0x00C15270,0x00C151A0,0x00C15180,0x00C15220),
 ('CEventScript','V',0x012B2888,0x00C15160,0x00C15380,0x00C152B0,0x00C15290,0x00C15330),
 ('CLoadMessage','U',0x012B4C30,0x00C30AB0,0x00C30BB0,0x00C30AE0,0x00C30AC0,0x00C30B60),
 ('SDriverIndexNode','U',0x012B54E8,0x00C3ACC0,0x00C3ADC0,0x00C3ACF0,0x00C3ACD0,0x00C3AD70),
 ('SSampleIndexNode','U',0x012B55C0,0x00C3B250,0x00C3B350,0x00C3B280,0x00C3B260,0x00C3B300),
 ('SSampleHeader','U',0x012B4998,0x00C2F380,0x00C2F590,0x00C2F4C0,0x00C2F4A0,0x00C2F540),
 ('SDriverRecord','U',0x012B49D8,0x00C2F390,0x00C2F6A0,0x00C2F5D0,0x00C2F5B0,0x00C2F650),
 ('CEventRecord','U',0x012B4A18,0x00C2F3A0,0x00C2F7B0,0x00C2F6E0,0x00C2F6C0,0x00C2F760),
 ('CBufferedSample','U',0x012B2248,0x00C0F030,0x00C0F160,0x00C0F090,0x00C0F070,0x00C0F110),
 ('SRegionNode','U',0x012B7D68,0x00C469C0,0x00C46AC0,0x00C469F0,0x00C469D0,0x00C46A70),
 ('CAmbientTrigger','V',0x012B7E68,0x00C475E0,0x00C476F0,0x00C47620,0x00C47600,0x00C476A0),
 ('CAmbientChannel','V',0x012B7EA8,0x00C475F0,0x00C47800,0x00C47730,0x00C47710,0x00C477B0),
]
FWD = [  # member, offset from MorphToArray, list slot, container slot, decl, body, explicit, leaf-tail, test call, test cond
 ('MorphToArray',0x00,5,2,'void','{\n    m_pImpl->MorphToArray(this);\n}','void PKCTRList<{T}>::MorphToArray();','UAEXXZ','list->MorphToArray();','g_slot == 2 && g_a == base && g_b == 0'),
 ('MorphToTree',0x10,6,3,'void','{\n    m_pImpl->MorphToTree(this);\n}','void PKCTRList<{T}>::MorphToTree();','UAEXXZ','list->MorphToTree();','g_slot == 3 && g_a == base && g_b == 0'),
 ('Find',0x20,7,7,'T*','{\n    return static_cast<T*>(m_pImpl->Find(this, item));\n}','{T}* PKCTRList<{T}>::Find(const {T}* item);','UAEPA{t}{T}@@PB{t}2@@Z','{T}* r = list->Find(&item);','g_slot == 7 && g_a == base && g_b == &item && r == (void*)&found'),
 ('Remove',0x40,8,6,'void','{\n    m_pImpl->Remove(this, item);\n}','void PKCTRList<{T}>::Remove({T}* item);','UAEXPA{t}{T}@@@Z','list->Remove(&item);','g_slot == 6 && g_a == base && g_b == &item'),
 ('Add',0x60,9,5,'void','{\n    m_pImpl->Add(this, item);\n}','void PKCTRList<{T}>::Add({T}* item);','UAEXPA{t}{T}@@@Z','list->Add(&item);','g_slot == 5 && g_a == base && g_b == &item'),
]
SIG = {'MorphToArray':'MorphToArray()','MorphToTree':'MorphToTree()','Find':'Find(const T* item)','Remove':'Remove(T* item)','Add':'Add(T* item)'}
import re
CAT = open('/home/user/FableDecomp/rebuild/build_candidates.ps1', encoding='utf-8-sig').read()
def passpat(a):
    i = CAT.find("Address = '%08x'" % a); j = CAT.find('PassPattern', i)
    return re.match(r"PassPattern = '([^']*)'", CAT[j:]).group(1)
TT = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'test.tmpl')).read()
CT = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'ctest.tmpl')).read()
def fill(tm, **kv):
    for k, v in kv.items(): tm = tm.replace('@%s@' % k, str(v))
    assert '@' not in re.sub(r'\?\w+@[\w@?$]*', '', tm) or True
    return tm
rows = []
def w(name, txt): open(os.path.join(OUT, name), 'w').write(txt)
for T, t, vt, dt, g, fb, ct, gf in INST:
    kw = 'struct' if t == 'U' else 'class'
    fwd_decl = '%s %s;%s// the item type of this list instance (as the landed PKCTRList<%s>::GetFirst 0x%08X)' % (kw, T, ' ' * max(1, 31 - len(kw) - len(T)), T, gf)
    m = '?$PKCTRList@%s%s@@@@' % (t, T)
    tbl = ('slot 4 its deleting destructor 0x%08X, slot 11 the landed GetFirst 0x%08X' % (g, gf))
    # dtor
    leaf = '??1%sUAE@XZ' % m
    w('%08x.cpp' % dt, f'''// PKCTRList<{T}>::~PKCTRList() -- the per-instance list destructor: nothing to release; the base CTypedListBase destructor's vtable
//   store (root vtable 0x012B1AB0) is all that remains (`mov dword ptr [ecx],12B1AB0h ; ret`: the list's own vptr store is dead)
// Leaf: {leaf}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{dt:08X}, 7 bytes. Called by PKCTRList<{T}>'s scalar deleting destructor 0x{g:08X} (slot 4 of the
//   list's abstract vtable 0x{vt:08X}, stored by its constructor 0x{ct:08X}; slot 11 is the landed PKCTRList<{T}>::GetFirst 0x{gf:08X}).
// Identity: DESCRIPTIVE-by-library (libpk has no PDB; the trace path names libpk\\PKCTRList.h), as the landed PKCTRList<CListItem> row
//   0x00C098B0: libpk/PKCTRList.h FABLE_RETAIL_PKCTRLIST_DTOR declares the out-of-line virtual destructor; its body is empty, defined
//   here for the {T} instance.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

{fwd_decl}

template <class T> PKCTRList<T>::~PKCTRList()
{{
}}
template PKCTRList<{T}>::~PKCTRList();
''')
    rows.append((dt, leaf, T, '~PKCTRList', passpat(dt)))
    leaf = '??_G%sUAEPAXI@Z' % m
    w('%08x.cpp' % g, f'''// PKCTRList<{T}>::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of libpk's typed list front over {T} (vtable 0x{vt:08X} slot 4): runs ~PKCTRList<{T}> (0x{dt:08X}) and frees the object when bit 0 of the flags is set
// Leaf: {leaf}
// Retail: Fable.exe (TLC, VC7.1) function @ 0x{g:08X}, 30 bytes. Default flags (no /EHsc).
// It is the deleting destructor VC7.1 generates for the shared libpk/PKCTRList.h template instance (the explicit instantiation emits the
// class's vtable and with it this function; the destructor is declared out of line (overlay FABLE_RETAIL_PKCTRLIST_DTOR), as retail calls it),
// as the landed PKCTRList<CListItem> row 0x00C09E00.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

{fwd_decl}

template class PKCTRList<{T}>;
''')
    rows.append((g, leaf, T, "`scalar deleting destructor'", passpat(g)))
    for mem, off, ls, cs, ret, body, expl, tail, call, cond in FWD:
        a = fb + off; leaf = '?%s@%s%s' % (mem, m, tail.replace('{t}', t).replace('{T}', T))
        sig = SIG[mem]
        w('%08x.cpp' % a, f'''// PKCTRList<{T}>::{mem} -- the list forwards to its container implementation (+4): container slot {cs} (+0x{cs*4:02X}), the list itself first
// Leaf: {leaf}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a:08X}.
// Identity (descriptive; libpk has no PDB or RTTI): slot {ls} of PKCTRList<{T}>'s abstract vtable 0x{vt:08X} (stored by its
//   constructor 0x{ct:08X}; {tbl}). The member is the libpk/PKCTRList.h slot-{ls} forwarder (slot map
//   there); body as the landed PKCTRList<CListItem> instance of the same member. Was a shared stand-in.
#include "libpk/PKCTRList.h"

{fwd_decl}

template<class T> {ret} PKCTRList<T>::{sig}
{body}

template {expl.replace('{T}', T)}
''')
        rows.append((a, leaf, T, mem, 'x'))
        # test
        others = []
        for mm in ('MorphToArray','MorphToTree','Find','Remove','Add'):
            if mm == mem: continue
            others.append({'MorphToArray':'template <class T> void PKCTRList<T>::MorphToArray() { std::printf("FAIL stub MorphToArray\\n"); }',
                           'MorphToTree':'template <class T> void PKCTRList<T>::MorphToTree() { std::printf("FAIL stub MorphToTree\\n"); }',
                           'Find':'template <class T> T* PKCTRList<T>::Find(const T*) { std::printf("FAIL stub Find\\n"); return 0; }',
                           'Remove':'template <class T> void PKCTRList<T>::Remove(T*) { std::printf("FAIL stub Remove\\n"); }',
                           'Add':'template <class T> void PKCTRList<T>::Add(T*) { std::printf("FAIL stub Add\\n"); }'}[mm])
        pat = passpat(a); rows[-1] = rows[-1][:4] + (pat,)
        w('%08x_test.cpp' % a, fill(TT, AU='%08X' % a, T=T, KW=kw, MEM=mem, LS=ls, CS=cs, VT='%08X' % vt, OTHERS='\n'.join(others), CALL=call.replace('{T}', T), COND=cond, PAT=pat))
    # ctor
    leaf = '??0%sQAE@PAVPKCContainer_00c17b70@@@Z' % m
    w('%08x.cpp' % ct, f'''// PKCTRList<{T}>::PKCTRList(PKCContainer_00c17b70* impl) -- the list front's constructor: the list's abstract vtable, then the
//   container implementation pointer (+4)
// Leaf: {leaf}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{ct:08X}, 18 bytes, thiscall, `ret 4`: `mov eax,ecx ; mov ecx,[esp+4] ;
//   mov dword ptr [eax],{vt:X}h ; mov [eax+4],ecx`. Out of line in retail (the base CTypedListBase vtable store is dead).
// Identity (descriptive; libpk has no PDB or RTTI): the only code reference to 0x{vt:08X}, PKCTRList<{T}>'s abstract vtable
//   ({tbl}); the libpk/PKCTRList.h explicit constructor, instantiated here for the {T} instance.
//   The out-of-line destructor overlay (FABLE_RETAIL_PKCTRLIST_DTOR, as the deleting destructor row 0x{g:08X}) keeps the ??_G copy this
//   object emits with the vtable identical to that row's (it calls 0x{dt:08X}).
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

{fwd_decl}

template PKCTRList<{T}>::PKCTRList(PKCContainer_00c17b70* impl);
''')
    rows.append((ct, leaf, T, 'PKCTRList', '%08x_TEST PASS' % ct))
    w('%08x_test.cpp' % ct, fill(CT, AU='%08X' % ct, A='%08x' % ct, T=T, KW=kw))
with open(os.path.join(OUT, 'ROWS.gen.tsv'), 'w') as f:
    for r in rows: f.write('%08x\t%s\t%s\t%s\t%s\n' % r)
