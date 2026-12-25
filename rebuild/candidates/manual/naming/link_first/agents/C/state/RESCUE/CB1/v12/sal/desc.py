"""desc.py: k/C_SALTABS_1/DESCRIPTIVE.tsv and the spec file: SDK names one-source:gamecoda-sdk (library member and slot), the OpenAL ones style"""
import os,re,glob
L=os.environ['L']; T=L+'/v12/sal/'; K='C_SALTABS_1'; H=sorted(glob.glob(L+'/v12/kt/head_*'))[0]
own=dict((q[0],(q[1],q[2])) for q in (l.rstrip('\n').split('\t') for l in open(T+'hand_new.tsv')) if len(q)==4 and q[0]==q[3])
sdk={q[0]:q[1:] for q in (l.rstrip('\n').split('\t') for l in open(T+'sdkobj.tsv'))}
DN={q[0].replace('0x','').lower():q[1] for q in (l.split('\t') for l in open(H+'/rebuild/oracles/descriptive_names.tsv',encoding='utf-8')) if len(q)>1}
exec(open(T+'slots.py').read())   # SLOT: address -> [(table,slot)]
de=['action\taddress\tsymbol\tbasis\tnote']; sp=[]
SP={'00c57f60':'the library has MixFrame of this class with three argument lists; this list is read from Fable.exe (SalMixer.obj)','00c57fc0':'the library has MixFrame of this class with three argument lists; this list is read from Fable.exe (SalMixer.obj)',
 '00c58040':'the library has MixFrame of this class with three argument lists; this list is read from Fable.exe (SalMixer.obj)','00c591c0':'the library has GetFrame of this class with one argument; the second one is read from Fable.exe (SalPlatform.obj)',
 '00c3f7f0':'the library has the class (SalPlatform.obj); its destructor is compiler-generated and only the deleting destructor 0x00C3F7D0 calls it'}
for a in sorted(own):
    old,n=own[a]
    if old==n: continue
    s=', '.join('slot %d of table 0x%08X'%(i,t) for t,i in SLOT.get(a,[])[:3]); q=sdk.get(n,['-','-'])
    if q[0]!='-' or a in SP:
        ba='one-source:gamecoda-sdk'; x='GameCODA SDK 2.10 CODAApi.lib, '+(SP[a] if a in SP else q[0]+(': the same name, %s bytes there'%q[1]))+('; '+s if s else '')+'; no PDB name'
    else:
        ba='style'; h=open(T+'src/%s.cpp'%a,encoding='latin-1').readline().strip(); h=re.sub(r'\s+',' ',h.split(' -- ',1)[1] if ' -- ' in h else h[3:])[:170]
        x='libpk audio driver; neither the SDK nor a PDB has an OpenAL output; class and method as in engine/CSalOutputOpenAL.h'+('; '+s if s else '')+'; '+h
    o=DN.get(a); de.append('\t'.join(('replace' if o else 'add',a,n,ba,x+('; was:'+o if o else ''))))
    d=n; m=re.match(r'\?\?([01]|_G)(\w+)@@',n); m2=re.match(r'\?(\w+)@(\w+)@@',n); c,f=(m[2],{'0':m[2],'1':'~'+m[2],'_G':'scalar_deleting_destructor'}[m[1]]) if m else (m2[2],m2[1])
    sp.append('\t'.join((a,c,f,x[:230]+'; the compiled name of the row is '+n)))
fl=['%s\t=flags\t-\t/O2 /Oy /W3 %s'%(a,open(T+'flags/'+a).read().strip()) for a in sorted(os.listdir(T+'flags'))]
open(L+'/k/%s/DESCRIPTIVE.tsv'%K,'w').write('\n'.join(de)+'\n'); open(L+'/k/%s.spec.tsv'%K,'w').write('\n'.join(sorted(sp+fl))+'\n'); print(len(de)-1,'lines',sum(x.startswith('replace') for x in de),'replace',sum('\tstyle\t' in x for x in de),'style',len(fl),'flags')
