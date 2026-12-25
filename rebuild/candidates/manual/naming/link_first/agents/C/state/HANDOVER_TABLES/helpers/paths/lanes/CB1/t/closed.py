import csv,os,re,sys
L=os.environ['L']; P='/home/user/FableDecomp/rebuild/candidates/manual/naming/link_first/agents/C/plans/'
for d,ks in (('C4',['C_ENGNAMES_1']),('C7',['C_SORTFAM_1']),('C3',['C_STRINGS_1','C_ATEXIT_1','C_STRINGS_2','C_STRINGS_3','C_STRINGS_4'])):
    R=list(csv.DictReader(open(P+d+'/EDITS.tsv'),delimiter='\t'))
    for k in ks:
        H={}
        for l in open(L+'/k/'+k+'/HAND.tsv').read().split('\n')[1:]:
            q=l.split('\t')
            if len(q)>3: H.setdefault(q[0],set()).add(q[1])
        E=0; left=0; n=0
        for r in R:
            m=re.search(r'([0-9a-f]{8})(?:\.cpp)?$',r['file_or_row']); a=m[1] if m else ''
            if a in H:
                x=int(re.match(r'\d*',(r['closes'] or '0'))[0] or 0)
                if r['old'] in H[a]: E+=x; n+=1
                else: left+=x
        tot={}
        print(k,'rows',len(H),'plan lines done',n,'entries closed by them',E,'| entries of its rows on lines not matched',left)
