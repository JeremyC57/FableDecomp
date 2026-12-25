import os,re,sys,json
D=os.environ['L']+'/v12/u3/'
rows=[l.split('\t') for l in open(D+'rows.tsv')]; F={r[0]:r[2] for r in rows}
SUS=re.compile(r'model|stand-in|header|local |Plan phase|NF\d|wave|placeholder|flat|declared here|landed as|invented|Dinkumware|struct |novtable|reinterpret|opt-in|was \?|QAE@PAV|PAX',re.I)
KEY=re.compile(r'^// ?(?:[A-Z][\w /-]{1,40}(?: \([^)]*\))?:(?: |$)|[A-Z][a-z]+ [a-z]+ \d|NF\d|Plan )')
def items(a):
    t=os.popen('git show HEAD:'+F[a]).read(); o=[]
    for l in t.split('\n'):
        if l.startswith('//'):
            if o and not KEY.match(l) and not l.startswith('// Leaf'): o[-1].append(l)
            else: o.append([l])
        elif l.startswith('#pragma') or not l.strip(): continue
        else: break
    return o
if __name__=='__main__':
    for a in sys.argv[1:]:
        print('=====',a)
        for i,it in enumerate(items(a)):
            if it[0].startswith('// Leaf'): continue
            print(('%d ? '%i if SUS.search(' '.join(it)) else '%d   '%i)+'\n    '.join(x[:260] for x in it))
