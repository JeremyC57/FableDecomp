"""xtables.py KIT TABLES.tsv: adds the class tables that no landed row binds (name, address) to the kit's TABLE_CHANGES.tsv; witness = the kit's row whose self is the class's ??_G or ??1. The address is
checked: slot 4 of the table in Fable.exe must be the row that is the class's ??_G in the kit."""
import os,sys,struct
sys.path.insert(0,os.environ['L']+'/t'); from neqx import *
K=os.environ['KITS']+'/'+sys.argv[1]; S={}
for l in open(K+'/SELF_SYMBOLS.tsv'):
    q=l.rstrip('\n').split('\t'); S.setdefault(q[1],q[0])
for l in open(os.environ['W']+'/rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: S.setdefault(q[1],q[0])
have={tuple(l.split('\t')[:3]) for l in open(K+'/TABLE_CHANGES.tsv')}; out=[]
for l in open(sys.argv[2]):
    n,a=l.rstrip('\n').split('\t'); m=n[4:-len('6B@')]; g=S.get('??_G%sUAEPAXI@Z'%m); s4='%08x'%struct.unpack('<I',bytes(rd(int(a,16)+16,4)))[0]
    if not g and n.startswith('??_7?$PKCTRList@'):   # the abstract list base: its deleting destructor has no name yet; slot 5 must be PKCTRList<T>::MorphToArray, the witness is the kit's constructor row of the list
        h=S.get('?MorphToArray@'+m+'UAEXXZ'); s5='%08x'%struct.unpack('<I',bytes(rd(int(a,16)+20,4)))[0]; c=S.get('??0'+m+'QAE@PAVPKCContainer_00c17b70@@@Z') or S.get('??1'+m+'UAE@XZ')
        if h!=s5: print('NOT PROVEN',n,a,'slot 5 is',s5,'the landed member is',h); continue
        r='add\t%s\t%s\t%s\t%s: the class table of the list base; its slot 5 is 0x%s, PKCTRList<T>::MorphToArray of this item type'%(n,a,c or h,sys.argv[1],h.upper())
        if tuple(r.split('\t')[:3]) not in have: out.append(r)
        continue
    if g!=s4: print('NOT PROVEN',n,a,'slot 4 is',s4,'the kit has',g); continue
    r='add\t%s\t%s\t%s\t%s: the class table of the kit\'s class; its slot 4 is 0x%s, the class\'s deleting destructor'%(n,a,g,sys.argv[1],g.upper())
    if tuple(r.split('\t')[:3]) not in have: out.append(r)
open(K+'/TABLE_CHANGES.tsv','a').write(''.join(r+'\n' for r in out)); print(len(out),'lines added')
