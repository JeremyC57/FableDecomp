"""objl.py: evidence for the three rows whose test includes the source: the same cases, with the logs of the test as they stand, on the row's OWN OBJECT. Its unnamed-namespace names (one hash per path) are read from
the object, so this cannot be a test of the repository. Prints PASS per row; with an argument 'ctl' the errors are then planted in the object's code."""
import sys,re,os
A=sys.argv[1:];sys.argv=['x']
import tg,trim
from ext import *
H={r:re.search(r'\?(A0x[0-9a-f]{8})',''.join(y[0] for y in syms(N+'obj/n/%s.obj'%r)))[1] for r in('005cacb9','0066a1e0','008099b0')}
old=dict(tg.SPEC)
def spec(r):
    s=dict(old[r]);s.pop('inc');s.pop('body');h=H[r];s['hand']=dict(s.get('hand',{}));s['names']=list(s.get('names',()))
    if r=='008099b0':
        s['call']='{ D result = 0; A3 a = { { (D)(things + (set >> 4)), self, 0x5a5a5a00 } }; D r = Subject((D)&result, (D)things, a); CHECK(r == (D)&result && result == self); }'
    if r=='0066a1e0':
        s['hand']['??RCThingFindHeightZBelowAt@?'+h+'@@QBE_NABVCThing@@@Z']=('HeightBelow',1);s['names'].append('HeightBelow')
        s['pre']+='extern "C" D __fastcall HeightBelow(D self, D, A1 a) { Look(); Put("height below("); Value(a.v[0], 0); Put(") "); CHECK(FIELD(self, 8, float) == 77); return Answer("height", 1) != 0; }\n'
    if r=='005cacb9':
        i=s['pre'].index('namespace { const CCharString WEAPON');j=s['pre'].index('\n',i);s['pre']=s['pre'][:i]+s['pre'][j+1:]+'class CThing; template <class T> class CIntelligentPointer { D table, item; }; template bool __fastcall IS_THING_ALIVE<CIntelligentPointer<CThing> >(const CIntelligentPointer<CThing>&);\n'
        s['init']+=' g_WEAPON_DESCRIPTION_STRING[0] = Word("Weapon_Description"); g_AUGMENTATIONS_MENU_ENTRY_NAME[0] = Word("Augmentations_Menu_Entry_Name");'
        s.pop('globals')
    return s
def src(r):
    """the test of the kit with the row's object under it instead of its source: the expected logs stay as they are"""
    t=open(N+'rec/%s.txt'%r).read().split('\n');rec=[l[6:] for l in t if l.startswith('@@log ')];e=[l[7:] for l in t if l.startswith('@@ends ')]
    tg.SPEC[r]=spec(r);x=tg.build(r,rec,list(zip(e[::2],e[1::2])));tg.SPEC[r]=old[r];return x
if __name__=='__main__':
    tg.tabs()
    for r in A or H:
        s=src(r);open(N+'rt/%s.objl.cpp'%r,'w').write(s);print(r,tg.run(r,s)[-900:],flush=True)
