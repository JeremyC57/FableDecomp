"""scafmark.py KIT : gives each helper function of ours in r/KIT/e the mark '// Fidelity: scaffolding, not retail; ...' at the end of its signature line; no line is added. Prints what it leaves"""
import re,sys,glob,os
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/%s/e/'%sys.argv[1]; F='// Fidelity: scaffolding, not retail; '; n=0
H=re.compile(r'^(?:static |inline )?[\w:<>,\* &]+?[ \*&](MakeOne|DestroyOne|KillOne|CopyOne|CopyResource|FirstUse|Make\w*|Reference\w*|Define\w*|Destroy\w*|Kill\w*|Copy\w*|Emit\w*)\([^;]*$|^(?:static |inline )?[\w:<>,\* &]+?[ \*&](MakeOne|DestroyOne|KillOne|CopyOne|CopyResource|FirstUse|Reference\w*|Define\w*|Emit\w*)\([^;]*\)\s*\{.*\}')
for f in sorted(glob.glob(R+'*.cpp')):
    b=open(f,newline='',encoding='latin1').read(); t=b.split('\n'); ch=False
    for i,l in enumerate(t):
        if re.search(r'// [Ss]caffolding, not retail[:;] ',l) and not l.startswith('//'):
            t[i]=re.sub(r'// [Ss]caffolding, not retail[:;] ',F,l); ch=True; n+=1; continue
        if l.startswith('//') or l.startswith('#') or '::' in l.split('(')[0] or 'Fidelity:' in l: continue
        m=H.match(l.rstrip('\r'))
        if not m: continue
        cr='\r' if l.endswith('\r') else ''; s=l.rstrip('\r').rstrip()
        why=''; j=i-1
        while j>=0 and t[j].startswith('//'):
            j-=1
        c=' '.join(x.strip('/ \r') for x in t[j+1:i]).lower()
        why='a use of the destructor, so that the compiler writes it' if re.search(r'Destroy|Kill',s) else 'makes the compiler write the class table and the functions in it' if 'table' in c else 'makes the compiler write the function'
        if '//' in s: print('BY HAND',os.path.basename(f),i+1,s[:150]); continue
        t[i]=s+'   '+F+why+cr; ch=True; n+=1; print(os.path.basename(f),i+1,t[i][:190])
        if j+1<i and re.match(r'// Scaffolding, not retail: ',t[j+1]): r=t[j+1][len('// Scaffolding, not retail: '):]; t[j+1]='// '+r[0].upper()+r[1:]
    if ch: open(f,'w',newline='',encoding='latin1').write('\n'.join(t))
print('SCAFMARK',sys.argv[1],n)
