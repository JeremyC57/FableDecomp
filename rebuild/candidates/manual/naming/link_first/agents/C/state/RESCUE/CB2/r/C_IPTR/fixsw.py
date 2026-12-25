"""fixsw.py KIT : adds the landed size switches of engine/CIntelligentPointer.h to the rows whose copy of a pointer's deleting destructor or constructor differs from its home (r/KIT/copychk.txt); compiles; keeps the row only when its own function stays equal"""
import sys,os,re,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; K=sys.argv[1]; R=L+'r/%s/'%K
SW={'004d6915':'TARGET_CREATURE_POINTER_OWNER_PASS32','004d6931':'TRESPASSER_CREATURE_POINTER_OWNER_PASS32','0065d7ba':'TAVERN_TABLE_POINTER_OWNER_PASS33','0065e133':'WELL_POINTER_CTOR_OWNER_PASS29','008fea41':'CINTELLIGENTPOINTER_CTHINGDEADCREATURE_SIZE_BODY'}
W={}
for l in open(R+'cc.log'):
    if l.startswith('NEWDIFF'):
        q=l.split(); 
        if q[2] in SW: W.setdefault(q[1],set()).add(SW[q[2]])
        else: print('no switch',q[1],q[2],l.rstrip()[-60:])
os.makedirs(R+'nosw',exist_ok=True); n=0
for a,s in sorted(W.items()):
    f=R+'e/%s.cpp'%a; t=open(f,encoding='latin-1').read(); open(R+'nosw/%s.cpp'%a,'w',encoding='latin-1').write(t)
    d=[x for x in sorted(s) if 'RETAIL_'+x+'\n' not in t]; i=re.search(r'(?m)^(?!//)',t).start(); t=t[:i]+''.join('#define FABLE_RETAIL_%s\n'%x for x in d)+t[i:]; open(f,'w',encoding='latin-1').write(t); n+=1
print('rows',n); open(R+'sw.txt','w').write('\n'.join(sorted(W))+'\n')
