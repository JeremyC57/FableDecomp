# cover.py KIT BASE: every changed line of the kit's sources by kind; lines of a kind the README has no sentence for are printed
import sys,os,re,subprocess,difflib,collections
K,B=sys.argv[1:3]; D=os.environ['KITS']+'/'+K; os.chdir(os.environ['W']); C=collections.defaultdict(list)
for l in open(D+'/FILES.tsv').read().splitlines():
    f=l.split('\t')[0]
    if not f.startswith('rebuild/'): continue
    try: old=subprocess.run(['git','show',f'{B}:{f}'],capture_output=True,check=True).stdout.decode('latin-1').replace('\r','').split('\n')
    except subprocess.CalledProcessError: C['new file'].append((f,'')); continue
    new=open(D+'/stage/'+f,encoding='latin-1').read().replace('\r','').split('\n'); a=re.search(r'([0-9a-f]{8})\.cpp$',f); a=a.group(1) if a else f
    for x in difflib.unified_diff(old,new,n=0,lineterm=''):
        if x[:3] in('---','+++') or x[0]=='@': continue
        s,t=x[0],x[1:].strip(); code=t.split('//')[0].strip()
        k='blank' if not t else 'comment' if not code else 'destructor' if re.match(r'virtual ~\w+\(\)( \{ ?\})?;?$',code) else 'virtual' if code.startswith('virtual ') else 'define' if code.startswith('#define') else 'access' if code in('public:','protected:','private:') else 'forward' if re.match(r'(class|struct|enum) \w+;$',code) else 'other'
        C[k+s].append((a,t))
for k,v in sorted(C.items()):
    print(k,len(v),'lines in',len({a for a,_ in v}),'files')
    if k[:-1] in('other','define','comment','new fil','forward','access') or k=='new file':
        for a,t in v[:int(os.environ.get('MAX','12'))]: print('   ',a,t[:170])
if len(sys.argv)>3:   # readme: one line that covers every changed line
    N={'virtual+':'virtual functions declared','virtual-':'virtual declarations with a wrong or made-up name removed','destructor-':'destructor declarations removed','destructor+':'destructor declarations added','access+':'access labels added (`private:` or another, as in the PDB)','access-':'access labels removed','blank+':'blank lines','blank-':'blank lines removed','comment+':'comment lines written','comment-':'comment lines removed','define+':'switches (`#define`) added','define-':'switches removed','forward+':'classes named for a signature','forward-':'forward declarations removed','other+':'other code lines written','other-':'other code lines removed','new file':'new files'}
    s='- Changed lines, all of them: '+'; '.join(f'{len(v)} {N[k]} ({len({a for a,_ in v})} files'+(': '+' '.join(sorted({'0x'+a.upper() if len(a)==8 else a for a,_ in v})) if k[:-1] in('other','comment','define') and len({a for a,_ in v})<=12 else '')+')' for k,v in sorted(C.items()))+'.'
    p=D+'/README.md'; t=open(p).read(); t=re.sub(r'- Changed lines, all of them:[^\n]*\n','',t); m="- The row's own function:"; assert m in t; open(p,'w').write(t.replace(m,s+'\n'+m,1)); print(s[:600])
