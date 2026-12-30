# noname.py KIT: after usedck.sh: the NONAME lines of the kit's rows (usedcopies.py on the new objects) as a README section before "## Landing"
import os,re,sys
K=sys.argv[1]; L=os.environ['L']; p=os.environ['KITS']+'/'+K+'/README.md'; f=f'{L}/uck_{K}/new.txt'
n=[c for c in (l.rstrip('\n').split('\t') for l in open(f)) if len(c)>6 and c[1]=='NONAME']; h={(c[0],c[3],c[6]) for c in (l.rstrip('\n').split('\t') for l in open(f.replace('new.txt','head.txt'))) if len(c)>6 and c[1]=='NONAME'}
s='## Used copies that call a name without a home (NONAME, `usedcopies.py`)\n\n'
if not n: s+='None in the rows of this kit.\n\n'
else:
    s+=f'{len(n)} in {len({c[0] for c in n})} rows. The bytes of the copy equal Fable.exe. The name that it calls is right and stands in the table at the top; its home has another name at HEAD, so no landed row defines the name. Each object has a copy of the function itself, compiler-made and equal to Fable.exe.\n\n| Row | Copy | It calls | Fable.exe calls | At HEAD already |\n|---|---|---|---|---|\n'
    s+=''.join(f"| 0x{c[0].upper()} | `{c[6]}` | `{c[3][5:]}` | 0x{c[4][16:24].upper()} `{c[4][25:]}` | {'yes' if (c[0],c[3],c[6]) in h else '**no**'} |\n" for c in n)+'\n'
t=open(p).read(); t=re.sub(r'^## Used copies that call a name without a home.*?(?=^## )','',t,flags=re.S|re.M); i=t.index('## Landing'); open(p,'w').write(t[:i]+s+t[i:]); print('NONAME',len(n),'new',sum((c[0],c[3],c[6]) not in h for c in n))
