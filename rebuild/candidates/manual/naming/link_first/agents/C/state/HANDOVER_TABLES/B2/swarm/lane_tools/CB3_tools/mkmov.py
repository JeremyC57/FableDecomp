# mkmov.py: in/C_MOVIEDTOR_1: the declared-only pointer destructor line goes (and the forward declaration directly above it that served only that line)
import os,re,glob,difflib,shutil
L=os.environ['L']; os.chdir(os.environ['W']); I=L+'/in/C_MOVIEDTOR_1'; shutil.rmtree(I,ignore_errors=True); os.makedirs(I+'/p'); E=[]
P=re.compile(r'^(class CScriptGameResourceObjectMovieBase;\r?\n)?template *<> *CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer\(\);[^\n]*\n',re.M)
for r in open(L+'/uc/movie23.txt').read().split():
    p=glob.glob(f'rebuild/src/compiled/*/*/*_{r}.cpp')[0]; t=open(p,encoding='utf-8',errors='surrogateescape',newline='').read(); u,k=P.subn('',t)
    if k!=1: print('no line',r); continue
    d=[l if l.endswith('\n') else l+'\n\\ No newline at end of file\n' for l in difflib.unified_diff(t.splitlines(True),u.splitlines(True),'a/'+p,'b/'+p)]
    open(f'{I}/p/{r}.diff','w',encoding='utf-8',errors='surrogateescape',newline='').write(''.join(d)); E.append((r,'V_NOPTRDTOR',f'{I}/p/{r}.diff')); print(r,sum(x[0]=='-' and x[:3]!='---' for x in d),end=' ')
w=lambda f,h,x: open(f'{I}/{f}','w').write(h+'\n'+''.join('\t'.join(y)+'\n' for y in x))
w('EDITS.tsv','row\tedit\tfile',E); w('HAND.tsv','owner\told\tnew\ttarget',[]); w('MODEL.tsv','row',[(e[0],) for e in E]); shutil.copy(L+'/in/C_TABSWITCH_1/KIT.tsv',I+'/KIT.tsv'); open(I+'/rows.txt','w').write('\n'.join(e[0] for e in E)+'\n'); print(len(E))
