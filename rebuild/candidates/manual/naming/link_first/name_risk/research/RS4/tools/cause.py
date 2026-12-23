"""cause.py: joins copy.pkl, emu.tsv, srcdef.pkl, reached.pkl -> work/cause.pkl (list of dicts, one per non-equal copy) and prints the table of causes.
site: where the object's text of the function stands (class text for a function the compiler makes): row = the row's own .cpp, hdr = shared header, vc = VC7.1's own headers, none = not found.
text: same / other (against the landed row's text). mode: the optimisation in force where the text stands (pragmas + flags), same / other."""
import os,pickle,collections as C,re
S=os.environ['S'];H=S+'/research/RS4/'
def load():
    R,fl=pickle.load(open(H+'work/copy.pkl','rb')); SD,U=pickle.load(open(H+'work/srcdef.pkl','rb')); use=pickle.load(open(H+'work/reached.pkl','rb'))
    EM={}
    for l in open(H+'work/emu.tsv'):
        w=l.rstrip('\n').split('\t'); EM[(w[0],w[1])]=(w[3],int(w[4]),w[5],w[6])
    out=[]
    for n,ho,ob,v,sh,reach,sel,hsel,zc,zh in R:
        if v=='equal': continue
        c=SD.get((n,ob),{}); h=SD.get((n,ho),{})
        def site(d):
            x=(d.get('func') or d.get('cls') or [None])[0]
            if not x: return 'none',''
            f=x[0]; return ('row' if f.startswith('src/') else 'vc' if f.startswith('VC/') else 'hdr'),f
        def texts(d): return {x[3] for x in d.get('func',())} , {x[4] for x in d.get('cls',())}
        (cs,cf),(hs,hf)=site(c),site(h); cF,cC=texts(c); hF,hC=texts(h)
        text='same' if (cF&hF if cF and hF else (cC&hC and not cF and not hF)) else 'other' if (cF or cC) and (hF or hC) else '?'
        st=lambda d,o:(((d.get('func') or [(0,0,0,0,'')])[0][4] if d.get('func') else (d.get('cls') or [(0,)*5+('',)])[0][5]))
        mc,mh=st(c,ob),st(h,ho); fc,fh=fl.get(ob),fl.get(ho)
        mode='same' if mc==mh and fc==fh else 'other'
        em=EM.get((n,sh)) or (('same',0,'','same bytes, the differing names mean one address') if v=='other spelling' else ('?',0,'',''))
        out.append(dict(n=n,home=ho,ob=ob,v=v,shape=sh,reach=reach,sel=sel,hsel=hsel,zc=zc,zh=zh,cs=cs,cf=cf,hs=hs,hf=hf,text=text,mode=mode,mc=mc,mh=mh,fc=fc,fh=fh,em=em[0],emu=em,used=n in use,und=U.get(n,n)))
    pickle.dump(out,open(H+'work/cause.pkl','wb')); return out
if __name__=='__main__':
    L=load(); print(len(L))
    print(C.Counter(d['em'] for d in L))
    for k,v in C.Counter((d['em'],d['cs'],d['hs'],d['text'],d['mode']) for d in L).most_common(70): print(v,*k)
