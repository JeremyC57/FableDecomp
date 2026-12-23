"""simple.py: rows whose class token is a propagated label: the class of the table they store"""
import sys; ARG=sys.argv[1:]; sys.argv=sys.argv[:1]
from ccrow import *
import re,proof,difflib
from visit import tgt
J={'00c5d790':('CCreatureAction_SummonerFlameSlice','CLockedHandler_00c5d750',0),'00c17b10':('CPixelShaderData','CMorphableNode_00c185b0',0),'00c331a0':('CScriptDefinitionManager','CAIStateGroupBase_00c3c660',0),
'00550800':('T','CIVCountedPointeeBase',1),'00f36c90':('T','CDynamicObjectHeapBase',1),'00c17ad0':('T','CVtable_012b2db0',1),'00c31e80':('T','CVtable_012b4e00',1)}
def new(a): c=J[a]; return '??1%s@@%sAE@XZ'%(c[1],'U' if c[2] else 'Q')
if __name__=='__main__':
    for a,(x,y,v) in J.items():
        O=open(src[a],encoding='utf-8',errors='surrogateescape').read(); t=re.sub(r'\b%s\b'%x,y,O)
        if v: t=t.replace('    ~%s();'%y,'    virtual ~%s();'%y)
        l='// Leaf: %s\n'%new(a)
        t=re.sub(r'// Leaf: \S+\n',l,t,1) if re.search(r'// Leaf: \S+\n',t) else t.replace('\n','\n'+l,1)
        o,e=compile(a,t,'simple')
        if not o: print(a,'no',e[:2]); continue
        own=proof.check(a,o,new(a)); u=tgt(o,new(a),a); print(a,own,u)
        proof.note('simple',a,'class of the table it stores','yes',own,' ; '.join('%s at %s'%z for z in u),'patches/%s.shared.diff'%a)
        open(ME+'/patches/%s.shared.diff'%a,'w',errors='surrogateescape').write(''.join(difflib.unified_diff(O.splitlines(1),t.splitlines(1),'a/'+os.path.relpath(src[a],W),'b/'+os.path.relpath(src[a],W))))
    proof.save()
