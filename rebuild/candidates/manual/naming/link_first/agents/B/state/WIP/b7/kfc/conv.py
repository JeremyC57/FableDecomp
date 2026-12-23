import glob,re,subprocess
W='/opt/fable_lane/p9_b7/wt2'; K='/opt/fable_lane/p9_b7/kfc/'
for a in [a for a in open(K+'A.txt').read().split() if a not in ('009e5120','009e51c0','009e6fa0')]:
    f=glob.glob(W+'/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0][len(W)+1:]; t=subprocess.run(['git','-C',W,'show','origin/FullDecomp:'+f],capture_output=True).stdout.decode('utf-8'); open(K+'hd/%s.head.cpp'%a,'w',encoding='utf-8',newline='').write(t)
    c=0
    def s(p,r):
        global t,c
        t,n=re.subn(p,r,t); c+=n; return n
    d=s(r'bool operator<\(const CCharString& ?(\w*)\) ?const',r'bool FastCompare(const CCharString& \1) const')
    u=s(r'\.operator<\(',r'.FastCompare(')+s(r'a\.first < b\.first',r'a.first.FastCompare(b.first)')
    s(r'\?\?MCCharString@@QBE_NABV0@@Z \(FableWin\.pdb; was the descriptive FastCompare -- naming wave 20\)','?FastCompare@CCharString@@QBE_NABV1@@Z (Ego_r, FableWin, Ego_d)')
    s(r'CCharString::operator<(?!<)','CCharString::FastCompare'); s(r'\?\?MCCharString@@QBE_NABV0@@Z','?FastCompare@CCharString@@QBE_NABV1@@Z'); s(r'(direct |ladder of |^//   |\()operator<( calls?|\))',r'\1FastCompare\2')
    open(K+'p/%s.cpp'%a,'w',encoding='utf-8',newline='').write(t); left=[l.strip()[:150] for l in t.split('\n') if 'operator<' in l and 'operator<<' not in l or '??MCChar' in l]
    print(a,'decl',d,'use',u,left)
