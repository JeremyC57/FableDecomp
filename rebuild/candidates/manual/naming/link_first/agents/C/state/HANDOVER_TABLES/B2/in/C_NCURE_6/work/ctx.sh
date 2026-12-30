ctx () 
{ 
    awk -v p="$2" '/^#[ ]*if/{st[++n]=$0} /^#[ ]*el/{st[n]=st[n]" ||"$0} { if ($0 ~ p) {printf "%s:%d: %s\n", FILENAME, FNR, $0; for(i=2;i<=n;i++) print "      " substr(st[i],1,140)} } /^#[ ]*endif/{n--}' $1
}
