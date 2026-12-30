"""n10.py : cures after the 6b trial of 30 Dec (20 pairs): no new pick-any copy of a strong home, template instances as template definitions, one file for functions of one .cpp"""
import re,os,shutil
from base import *
st='w/C_ONE_02/rebuild/'
def p(a): return st+'src/compiled/'+ent[a]['Source']
def rd(q): return open(q,encoding='latin1',newline='').read().replace('\r\n','\n')
def wr(q,t): os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='latin1',newline='').write(t)
def ed(a,*s):
    t=rd(p(a))
    for o,n in s: assert t.count(o)==1,(a,o[:80],t.count(o)); t=t.replace(o,n)
    wr(p(a),t)
# 1 StopSound written out where Fable.exe has it expanded: the class only declares it, so no copy comes into the object
for a in('0078f6e0','00794c10'):
    ed(a,('    StopSound(LoopingSound);\n','''    unsigned long sound = LoopingSound;                  // StopSound, expanded in Fable.exe
    CTCSoundPlayer* player;
    if (GetParentThing().GetTC(TCI_SOUND_PLAYER, &player))
        player->StopAttachedSound(sound);
'''))
ed('0078f6e0',('#define FABLE_RETAIL_CTCDIVINEWRATH_STOPSOUND_INLINE\n','')); ed('00794c10',('#define FABLE_RETAIL_CTCDIVINEWRATH_STOPSOUND_INLINE\n',''))
t=rd(p('0079d020')); i=t.index('inline void CTCBulletTime::StopSound'); j=t.index('void CTCBulletTime::ImmediateCancel'); t=t[:i]+t[j:]
o='''// Shape: StopSound is an ordinary member whose other call (in Pause, 0x0079CF30) stays out of line at 0x0079CEE0; it is expanded here
// (its by-value handle is loaded before the presence test).'''; assert o in t
t=t.replace(o,'''// Shape: StopSound (0x0079CEE0, tc_bullet_time.cpp) is an ordinary member, called by Pause 0x0079CF30 and expanded here; its body is written
// out below (the handle is loaded before the presence test), so that this object holds no copy of it.''')
o='    StopSound(LoopSound);\n'; assert t.count(o)==1
t=t.replace(o,'''    unsigned long sound = LoopSound;
    CTCSoundPlayer* player;
    if (GetParentThing().GetTC(TCI_SOUND_PLAYER, &player))
        player->StopAttachedSound(sound);
'''); wr(p('0079d020'),t)
# 2 lib_bank_file.cpp: EntryExists (274) and GetMaxEntryIndex (367) in one file
h=rd(W+'rebuild/src/compiled/'+ent['009cc190']['Source']); body=h[h.index('bool CBankFile::EntryExists'):].strip('\n')
ed('009cc350',('#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES\n','#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27\n#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS\n#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES\n#define FABLE_RETAIL_CBANKFILE_ENTRY_VALIDITY_PASS33\n'),
 ('#define FABLE_RETAIL_CBANKFILE_ADDENTRYMULTIPLEFILES\n',''),
 ('// and the packed branch folds','// and the packed branch folds'),
 ('#include "engine/CBankFile.h"\n\n','''#include "engine/CBankFile.h"

// 0x009CC190, its own row; same source file (lib_bank_file.cpp 274-284), expanded in the function below.
'''+body+'\n\n'))
c=h[:h.index('#define')].rstrip('\n').split('\n'); c=[l for l in c if l.startswith('//')]
wr(p('009cc190'),'\n'.join(c)+'\n// TU: lib_bank_file.cpp (FableWin.pdb, lines 274-284). CBankFile::GetMaxEntryIndex 0x009CC350 of the same file has it expanded, so both stand in the file\n//   of 0x009CC350, which is included below with no code of its own (Option S).\n#include "../src/compiled/%s"\n'%ent['009cc350']['Source'])
# 3 tc_will_lightning.cpp: GetTargets (1081) and InitialiseBeams (1457) in one file
ed('007a16f0',('\ninline bool CTCWillLightning::GetTargets(','\nbool CTCWillLightning::GetTargets('),
 ('// The body of GetTargets is the text of row 007a0d90, here as an inline member, so that this object holds only a pick-any copy of it.','// GetTargets 0x007A0D90 stands here, once: same source file (tc_will_lightning.cpp 1081-1268, this function 1457-1490); its row includes this file.'))
h=rd(W+'rebuild/src/compiled/'+ent['007a0d90']['Source']); c=[l for l in h[:h.index('#define')].rstrip('\n').split('\n') if l.startswith('//')]
wr(p('007a0d90'),'\n'.join(c)+'\n// TU: tc_will_lightning.cpp 1081-1268 (FableWin.pdb). InitialiseBeams 0x007A16F0 of the same file needs the body in sight, so both stand in the file of\n//   0x007A16F0, which is included below with no code of its own (Option S).\n#include "../src/compiled/%s"\n'%ent['007a16f0']['Source'])
# 4 tc_targeted.cpp: GetNumTargetPoints stands in the landed unit of 0x007EA580
t=rd(p('007ea2d0')); 
wr(p('007ea2d0'),'''// CTCTargeted::GetNumTargetPoints() const -- the number of targeting-cursor helper points of the thing's graphic appearance, 0 without one
// Leaf: ?GetNumTargetPoints@CTCTargeted@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007EA2D0.
// Callee: CTCGraphicAppearance::GetNoHelperPoints 0x004BDE90, with TARGETING_CURSOR_POSITION_NAME 0x013BAC50 and 1.0f.
// TU: tc_targeted.cpp 136-143 (FableWin.pdb). GetAllTargetPoints 0x007EA580 of the same file has it expanded; the landed unit of that row defines
//   both, and is included below with no code of its own (Option S).
#include "../src/compiled/%s"
'''%ent['007ea580']['Source'])
# 5 template members and function templates: a template definition with one instance (pick-any, as in Fable.exe's own files), not a specialisation
ed('0075f4e0',('template <> C3DVector* vector<C3DVector>::erase(C3DVector* position)\n','template <class T, class A> T* vector<T, A>::erase(T* position)\n'),
 ('    return position;\n}\n}\n','    return position;\n}\ntemplate C3DVector* vector<C3DVector>::erase(C3DVector* position);\n}\n'))
ed('0088c7c0',('template <> void __fastcall __push_heap(SKeyedPair* first, int hole, int top, SKeyedPair value, SKeyGreater comp)\n{\n    int parent','template <class _It, class _Dist, class _Tp, class _Cmp> void __fastcall __push_heap(_It first, _Dist hole, _Dist top, _Tp value, _Cmp comp)\n{\n    _Dist parent'),
 ('    first[hole] = value;\n}\n}\n','    first[hole] = value;\n}\ntemplate void __fastcall __push_heap(SKeyedPair*, int, int, SKeyedPair, SKeyGreater);\n}\n'))
ed('008ac180',('ForwardIter __fastcall __uninitialized_fill_n(ForwardIter first, Size n, const T& x, const __false_type&);\ntemplate <> CScriptThing* __fastcall __uninitialized_fill_n(CScriptThing* first, unsigned int n, const CScriptThing& x, const __false_type&)\n{\n    CScriptThing* cur = first;\n','ForwardIter __fastcall __uninitialized_fill_n(ForwardIter first, Size n, const T& x, const __false_type&)\n{\n    ForwardIter cur = first;\n'),
 ('        new (cur) CScriptThing(x);\n    return cur;\n}\n}\n','        new (cur) T(x);\n    return cur;\n}\ntemplate CScriptThing* __fastcall __uninitialized_fill_n(CScriptThing*, unsigned int, const CScriptThing&, const __false_type&);\n}\n'))
