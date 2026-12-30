from fin2 import *
for k in ME:
    if k in DONE or not pre[k]:continue
    sr={f for f in ED[k] if isrc(f)};s=set();per=[]
    for a in sorted(pre[k],key=lambda x:POS[x]):
        x=set(P.get((a,k),[]))&sr;s|=x;per.append((a,len(x)))
    print(k,'rows',len(sr),'shared rows (union)',len(s),'left if they go',len(sr-s),per,'hdr',[os.path.basename(f) for a in pre[k] for f in P.get((a,k),[]) if ihdr(f)])
print({k:' > '.join(tail(k)) for k in ME if k not in DONE and suc[k]})
u=[r for r in tsv(SW+'DEPS.tsv')];print('open hand files by kit',[(r['kit'],r['hand_files_open']) for r in u if r['hand_files_open'] not in('0','0 (draft)')])
print('sum',sum(int(r['hand_files_open']) for r in u if r['hand_files_open'].isdigit()),'how',sum(int(r['hand_lines_how']) for r in u),'check',sum(int(r['hand_lines_check']) for r in u),'eqH',sum(int(r['texts_equal_HEAD_open']) for r in u),'faulty',sum(int(r['faulty_texts']) for r in u if r['state']!='landed'))
print('void needs');[print(r['kit'],'|',r['needs_void_now']) for r in u if r['needs_void_now']!='-']
