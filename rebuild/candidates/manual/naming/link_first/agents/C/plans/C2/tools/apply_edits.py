#!/usr/bin/env python3
"""apply_edits.py ROOT EDITS.jsonl [--write] [--only ROW,ROW] [--out DIR]
Text edits of one group: each line {"file": path below ROOT, "row": address, "old": text, "new": text, "count": n} (or "re": pattern in place of "old").
Every `old` must stand exactly `count` times in the file as earlier edits left it, else the file is refused; one refusal and nothing is written (exit 1).
--write changes ROOT; --out DIR writes the edited files flat into DIR for a trial compile and leaves ROOT alone."""
import sys,json,re,os
def main():
    a=sys.argv[1:];write='--write' in a;out=a[a.index('--out')+1] if '--out' in a else None;only=set(a[a.index('--only')+1].split(',')) if '--only' in a else None
    if out:os.makedirs(out,exist_ok=True)
    root,ed=a[:2];T={};bad=[]
    for n,l in enumerate(open(ed,encoding='utf-8'),1):
        if not l.strip():continue
        e=json.loads(l)
        if only and e['row'] not in only:continue
        p=root+'/'+e['file']
        if p not in T:T[p]=open(p,encoding='utf-8',errors='surrogateescape',newline='').read()
        t=T[p];crlf='\r\n' in t;c=e.get('count',1)
        f=(lambda s:s.replace('\n','\r\n')) if crlf else (lambda s:s)
        if 're' in e:
            k=len(re.findall(e['re'],t,re.M))
            if k!=c:bad.append((n,e['row'],'pattern found %d times, wanted %d: %s'%(k,c,e['re'][:70])));continue
            T[p]=re.sub(e['re'],f(e['new']),t,flags=re.M)
        else:
            k=t.count(f(e['old']))
            if k!=c:bad.append((n,e['row'],'text found %d times, wanted %d: %s'%(k,c,e['old'][:70].replace('\n','|'))));continue
            T[p]=t.replace(f(e['old']),f(e['new']))
    for b in bad:print('REFUSED line %d row %s: %s'%b)
    print('files',len(T),'refused',len(bad))
    if bad:return 1
    for p,t in T.items():
        q=p if write else (out+'/'+os.path.basename(p) if out else None)
        if q:
            with open(q,'w',encoding='utf-8',errors='surrogateescape',newline='') as f:f.write(t)
    return 0
if __name__=='__main__':sys.exit(main())
