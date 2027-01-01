"""sem.py PAIR.. (HOME:ROW) : as show.py, but registers, stack slots, moves between them, push/pop and padding are left out: only memory fields, constants, tests, calls; prints the lines that differ with one line of context"""
import sys,os,re,csv,difflib; PA=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); import show; from show import *
R8={'al','ah','bl','bh','cl','ch','dl','dh'}
def tok(L):
    o=[]
    for p,m,t in L:
        if m in('nop','int3','leave') or (m in('push','pop') and re.fullmatch(r'\w{2,3}',t)): continue
        t=re.sub(r'(dword|qword|byte|word|tbyte|xword) ptr ',lambda k:{'dword':'','qword':'q','byte':'b','word':'w'}.get(k[1],'t'),t)
        t=re.sub(r'\[(esp|ebp)[^\]]*\]' if 'esp' in t else r'\[esp[^\]]*\]','S',t); t=re.sub(r'\b(e?[abcd]x|e?[sd]i|ebp|esp|[abcd][lh])\b',lambda k:'r8' if k[1] in R8 else 'sp' if k[1]=='esp' else 'r',t)
        if m[0]=='j' : t='' if t.startswith('+') else t
        if t in('r, r','r, S','S, r','r8, S','S, r8','r8, r8') and m in('mov','lea'): continue
        if m=='lea' and re.fullmatch(r'r, \[r\]',t): continue
        if m in('add','sub') and t.startswith('sp'): continue
        o.append((p,m+' '+t))
    return o
if __name__=='__main__':
    RR=list(csv.DictReader(open(K7+'used/SCAN.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE))
    for q in PA:
        h,a=q.split(':'); o=Ob(L7+'w/used/obj/%s.obj'%a)
        for r in [r for r in RR if r['home']==h and r['row']==a]:
            n=ah(r['function_RS4']) if r['name_now']=='same' else r['name_now']; x,y=tok(side_exe(int(h,16))),tok(side_obj(o,n)); print('####',h,a,n[:130],r['used_now'])
            for tg,i1,i2,j1,j2 in difflib.SequenceMatcher(None,[k for _,k in x],[k for _,k in y],autojunk=False).get_opcodes():
                if tg=='equal': print('   ='+(' %d lines; '%(i2-i1) if i2-i1>1 else ' ')+x[i2-1][1][:80]); continue
                for k in range(max(i2-i1,j2-j1)): print(' R %-58s| C %s'%(('%x %s'%x[i1+k])[:58] if i1+k<i2 else '',('%x %s'%y[j1+k])[:74] if j1+k<j2 else ''))
