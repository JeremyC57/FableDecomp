"""texts2.py : final texts of C_ONE_LEFT2 into w/LEFT2 (repeatable): a1 b5 c1 c2 d1 on the snapshot, 006b6560, 007a3bc0 and the thin rows 00cd27b4 00cd2c1e; comments brought up to date"""
import os,sys,glob,subprocess,shutil
S=os.environ['S']; K=S+'/keep/ED6/L2/'; R=S+'/lanes/ED2/snap/'; D='w/LEFT2/'; shutil.rmtree(D+'rebuild',ignore_errors=True); rows=set()
for s in('a1','b5','b6','b7','b8','c1','c2','d1'): subprocess.check_call(['python3',K+s+'.py',D]); rows|=set(open(D+'rows').read().split())
rp=lambda a:glob.glob(R+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0][len(R):]
def rd(a):
    p=D+rp(a); return open(p if os.path.exists(p) else R+rp(a)).read()
def put(a,t): p=D+rp(a); os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w').write(t); rows.add(a)
def rep(t,*P):
    for a,b in P: assert t.count(a)==1,(t.count(a),a); t=t.replace(a,b)
    return t
def drop(t,*P):
    L=t.split('\n')
    for p in P: assert sum(l.startswith(p) for l in L)==1,p; L=[l for l in L if not l.startswith(p)]
    return '\n'.join(L)
E='UCThemeChannel@CIDrawEnvironmentParams@@'; FI='?_M_fill_insert@?$vector@'+E+'V?$allocator@'+E+'@std@@@std@@QAEXPA'+E+'IABU34@@Z'; FL='??$fill@PA'+E+'U12@@std@@YIXPA'+E+'0ABU12@@Z'
put('006b6b30',rep(rd('006b6b30'),('// Leaf: ?_M_fill_insert@\n','// Leaf: '+FI+'\n'),
 ('uninitialized_fill_n 0x006B6590, ~CThemeChannel','uninitialized_fill_n 0x006B6590 (both assigning helpers call operator= 0x006B6180), ~CThemeChannel'),
 ('''The helpers are same-TU noinline bodies (auto_inline off), so VC7.1
//   keeps''','''The helpers are those of stlport/fable_containers.h, kept out of line, so VC7.1
//   keeps'''),('#define FABLE_RETAIL_STLP_VECTOR\n','// Classes: std::vector from stlport/fable_containers.h, CThemeChannel with its real members (CArray texture sets) from engine/CIDrawEnvironment.h.\n#define FABLE_RETAIL_STLP_VECTOR\n')))
f=glob.glob('w/a1/rebuild/src/compiled/*/*/*_006b6560.cpp')[0]
put('006b6560',rep(open(f).read(),('// Leaf: ??$fill@\n','// Leaf: '+FL+'\n'),('0x006B6560, 37 bytes','0x006B6560, 40 bytes'),('std::fill(CThemeChannel*','std::fill(CIDrawEnvironmentParams::CThemeChannel*')))
put('004498c0',rep(rd('004498c0'),('''// 16-byte vector; engine/CPlayerManager.h carries the PDB offsets), modelled locally as at 0x00449990. CPlayer from
// engine/CPlayer.h (Number +0x28).
''','''// 16-byte vector); both classes from the shared headers, CPlayer::Number +0x28.
// Unit: DestroyPlayers 0x0044A070 stands below and expands this function; its row includes this one.
''')))
put('0044a070',rep(rd('0044a070'),('''// (engine/CPlayerManager.h carries the PDB's 16-byte vector, so the class is modelled locally as the landed
// PrepareForLoad 0x00449C30 does); CPlayer::Number +0x28.
''','''// (engine/CPlayerManager.h); CPlayer::Number +0x28 (engine/CPlayer.h).
'''),('#include "../src','// Option S thin row: the unit is the row of GetPlayer 0x004498C0, which this function expands; DestroyPlayers stands there.\n#include "../src')))
put('0092ae70',rep(drop(rd('0092ae70'),'// Plan phase 4'),('the look turn\n//          speed @ 0x0138CBA8.','the look turn\n//          speed LookFov @ 0x0138CBA8, a static float of the file in all three PDBs.'),
 ('#include "../src','// Option S thin row: the unit is the row of PracticeSkills 0x0092A8A0, which reads the same LookFov; LookAtLeaderBoard stands there.\n#include "../src')))
put('0092afe0',rep(drop(rd('0092afe0'),'// Plan phase 4'),('turn\n// speed 0x0138CBA8 (0.01f, read as a variable).','turn\n// speed LookFov 0x0138CBA8 (0.01f), a static float of the file in all three PDBs.'),
 ('#include "../src','// Option S thin row: the unit is the row of PracticeSkills 0x0092A8A0, which reads the same LookFov; LookAtMap stands there.\n#include "../src')))
put('005a04f7',rep(rd('005a04f7'),('''0x005C8459), Compare / operator== as in ConstructActualWantedInventoryPC
//   0x005A5B31. auto_inline(off) keeps them''','''0x005C8459), Compare / operator== as in ConstructActualSellInventoryPC
//   0x005A4CDD (inline specialisations in a speed region: copies with the bytes of 0x00411570 and 0x004115A0). auto_inline(off) keeps GetDef''')))
put('007a3bc0',open(glob.glob('w/L1m/rebuild/src/compiled/*/*/*_007a3bc0.cpp')[0]).read())
for a in('00cd27b4','00cd2c1e'): put(a,open(glob.glob('w/L1m/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]).read())
# operator==(const char*) in the two map transfers: an inline specialisation in a speed region, as in 005a04f7 (here expanded by the row, which calls Compare, as in Fable.exe)
T=rd('005a04f7'); i=T.index('template <> inline\nlong __fastcall CBasicString<char>::Compare'); CM=T[i:T.index('template <> inline\n',i+5)].replace('(const char* a, const char* b)\n','(const char* a, const char* b)   // 0x00411570\n')
for a in ('00475026','0047550f'):
    put(a,rep(rd(a),('#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO\n',''),('#include "fable_string.h"\n','#include "fable_string.h"\n'+"""// Inline-budget: this function expands operator==(const char*) 0x004115A0 three times and calls Compare 0x00411570 in each; the home 0x004115A0 is speed code
// with Compare in place. Both are specialised here in a speed region, so the copies have the homes' 88 and 40 bytes (as in the row of 0x005A4CDD).
#ifdef _MSC_VER
#pragma optimize("ty", on)
#endif
"""+CM+"""template <> FABLE_FORCEINLINE
bool CBasicString<char>::operator==(const char* text) const { return Compare(PData, text) == 0; }   // 0x004115A0
#ifdef _MSC_VER
#pragma optimize("", on)
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
""")))
k_='#define FABLE_RETAIL_STLP_MAP\n'; put('00ce7670',rep(rd('00ce7670'),(k_,'// ~map 0x00CDBFB0 is called too, so it and the tree\'s destructor are declared only as well.\n'+k_+'#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY\n#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY\n')))
# unused copies in another form than their home, equal to a landed copy (EXTRA_RULES "pick-any debt"): a note in the source, and the builder's --pk-debt list
import re
def sym(a,pre):   # the full name from the trial object
    r={x.decode() for x in re.findall(rb'[?][!-~]+',open('w/LEFT2/on/obj/%s.obj'%a,'rb').read()) if x.startswith(pre.encode())}; assert len(r)==1,(a,pre,r); return r.pop()
out=['address\tsymbol\temitter']
for a,pre,e in (('007a3bc0','??0?$_Rb_tree_base@','006dbfe0'),('007a3bc0','??0?$_Rb_tree@','006dbfe0')):
    s=sym(a,pre); t=rd(a); i=t.index('#define ') if '#define ' in t else t.index('#include '); out.append('\t'.join((a,s,e)))
    put(a,t[:i]+"// Pick-any: %s -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x%s's copy (EXTRA_RULES 2026-12-18 pick-any debt)\n"%(s,e.upper())+t[i:])
open(S+'/lanes/ED2/PKD_LEFT2.tsv','w').write('\n'.join(out)+'\n')
open(D+'rows','w').write('\n'.join(sorted(rows))+'\n'); print(len(rows),'rows')
TO='004b1590 004b4aa0 006d50c0'.split()                       # only the test changes; the builder takes them as rows with HEAD's text
for a in TO: put(a,open(R+rp(a)).read())
open(D+'rows','w').write('\n'.join(sorted(rows))+'\n')
