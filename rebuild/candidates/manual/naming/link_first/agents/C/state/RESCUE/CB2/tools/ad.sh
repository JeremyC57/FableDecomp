# ad.sh KIT ROW SYMPART : asm diff of HEAD's object against the trial object, one function
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/$1
f(){ llvm-objdump -dr --no-show-raw-insn $1 | awk -v s="$2" 'index($0,">:"){p=index($0,s)>0} p' | sed -E 's/^ *[0-9a-f]+: *//; s/<[^>]*>//; s/0x[0-9a-f]+ *$//' | grep -v "^\s*[0-9a-f]*:\s*IMAGE_REL\|^$" ; }
diff -y -W 150 --suppress-common-lines <(f $R/cmp/$2.head.obj "$3") <(f $R/e/$2.obj "$3") | head -${4:-60}
