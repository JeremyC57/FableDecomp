#!/usr/bin/env python3
"""sites.py: where each emitting row gets its class definitions from. defs(addr) -> {qualified class: (file, line, bases text, body text, base names)}
after the preprocessor (so per branch of a shared header). As a program: work/sites.pkl for all emitters."""
import os,re,subprocess,pickle,collections,sys
import ct
S=os.environ['S']; W=ct.W; R=S+'/research/RS2/work/'
TOK=re.compile(r'^# (\d+) "([^"]*)"[^\n]*$|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|[A-Za-z_]\w*|::|[{}();<>:,=]|\n',re.M)
def pp(a,inc=(),src=None):
    p=ct.path(a); t=src if src is not None else open(p,encoding='utf-8',errors='replace').read()
    d=[f for f in ct.FL.get(a,[]) if f.startswith('/D')]
    cmd=[x for x in ct.BASE if x not in('-S','-emit-llvm')]+['-D'+f[2:] for f in d]+['-I'+S+'/wine/vc71rtm/include']+['-I'+i for i in inc]+['-I'+W+'/rebuild/include','-I'+os.path.dirname(p),'-E','-x','c++','-','-o','-']
    return subprocess.run(cmd,input=t,capture_output=True,text=True,errors='replace').stdout
def defs(text):
    out={}; stack=[]; file='';line=0; toks=[]
    for m in TOK.finditer(text):
        if m.group(1): line=int(m.group(1))-1; file=m.group(2); continue
        x=m.group(0)
        if x=='\n': line+=1; continue
        toks.append((x,file,line,m.start(),m.end()))
    i=0; ns=[]; depth=0; n=len(toks)
    while i<n:
        x=toks[i][0]
        if x=='namespace':
            j=i+1; nm=''
            if j<n and toks[j][0] not in('{',';','='): nm=toks[j][0]; j+=1
            if j<n and toks[j][0]=='{': ns.append((nm or '`anon`',depth)); depth+=1; i=j+1; continue
        elif x in('class','struct') and i+1<n and re.match(r'[A-Za-z_]',toks[i+1][0]) and (i==0 or toks[i-1][0] not in('<',',','enum')):
            j=i+1; nm=toks[j][0]; j+=1
            while nm in('__declspec',) and j<n:                       # __declspec(novtable) X
                while toks[j][0]!=')': j+=1
                nm=toks[j+1][0]; j+=2
            while j<n and toks[j][0]=='::': nm+='::'+toks[j+1][0]; j+=2
            sp=None
            if j<n and toks[j][0]=='<' :                             # specialisation
                dd=0; k0=j
                while j<n:
                    if toks[j][0]=='<': dd+=1
                    elif toks[j][0]=='>': dd-=1
                    j+=1
                    if dd==0: break
                sp=text[toks[k0][3]:toks[j-1][4]]
            k=j
            if k<n and toks[k][0]==':' :
                while k<n and toks[k][0] not in('{',';'): k+=1
            if k<n and toks[k][0]=='{' and (k==j or toks[j][0]==':'):
                dd=0; e=k
                while e<n:
                    if toks[e][0]=='{': dd+=1
                    elif toks[e][0]=='}':
                        dd-=1
                        if dd==0: break
                    e+=1
                q='::'.join([a for a,_ in ns if a!='extern']+[nm])+(sp or '')
                bt=text[toks[j][4]:toks[k][3]] if k>j else ''
                tmpl=i>0 and toks[i-1][0]=='>'
                if q not in out: out[q]=dict(file=toks[i][1],line=toks[i][2],end=toks[min(e,n-1)][2],bases=' '.join(bt.split()),body=text[toks[k][4]:toks[min(e,n-1)][3]],tmpl=tmpl)
                i=e+1; continue
        if x=='{': depth+=1
        elif x=='}':
            depth-=1
            if ns and ns[-1][1]==depth: ns.pop()
        i+=1
    return out
def main():
    d=pickle.load(open(R+'db.pkl','rb')); em=sorted({o for x in d['tables'].values() for o in x['emit']}); out={}
    for a in em:
        D=defs(pp(a)); out[a]={k:v for k,v in D.items() if 'std' not in k and '/wine/' not in v['file']}
    pickle.dump(out,open(R+'sites.pkl','wb')); print(len(out),'rows',sum(map(len,out.values())),'definitions')
if __name__=='__main__':
    if len(sys.argv)>1:
        for k,v in defs(pp(sys.argv[1])).items():
            if '/wine/' not in v['file']: print(k,'|',v['bases'],'|',v['file'].replace(W,''),v['line'],v['end'],len(v['body']))
    else: main()
