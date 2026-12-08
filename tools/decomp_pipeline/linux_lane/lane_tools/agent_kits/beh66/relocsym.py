# relocsym.py <batchdir> <lvwdir>: the RELOCSYM check of grade.sh (relocation targets of each row object vs spec column 5).
import sys,glob,subprocess,os
B,L=sys.argv[1:3]; bad=0
for l in open(B+'/spec.tsv'):
    if not l.strip(): continue
    p=l.rstrip('\n').split('\t'); a,c=p[0],p[1]
    exp=set(p[4].split(';')) if len(p)>4 and p[4] else {'??2@YAPAXI@Z',f'??0{c}@@QAE@XZ'}
    f=glob.glob(f'{L}/*/*/{a}/{a}.obj')
    if not f: print('RELOCSYM',a,'no object'); bad+=1; continue
    r=subprocess.run(['objdump','-r',f[0]],capture_output=True,text=True).stdout
    got={x.split()[-1] for x in r.splitlines() if 'DISP32' in x.upper() or 'DIR32' in x.upper()}
    h=subprocess.run(['objdump','-h',f[0]],capture_output=True,text=True).stdout
    secs=[x.split()[1] for x in h.splitlines() if x.strip()[:1].isdigit()]
    extra=[s for s in secs if s not in('.drectve','.debug$S','.text','.debug$F')]
    if got!=exp or extra: print('RELOCSYM',a,'got',sorted(got),'want',sorted(exp),'extra sections',extra); bad+=1
print('RELOCSYM_CHECK', 'OK' if not bad else f'{bad} BAD')
