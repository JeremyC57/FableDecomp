# usage: mkwork.py KITS.tsv > work.js ; KITS.tsv: kit, lane, mode(build|gate), after(marker kit or -), note
import sys,json
kits=[]
for l in open(sys.argv[1]):
    l=l.rstrip('\n')
    if not l or l[0]=='#': continue
    k,lane,mode,after,note=l.split('\t'); kits.append(dict(kit=k,lane=int(lane),mode=mode,after=after,note=note))
print("""export const meta = {
  name: 'kit-work',
  description: 'Build, compare with Fable.exe and gate the kits that are prepared, one kit at a time in each lane',
  phases: [{ title: 'Build', detail: 'refresh on the head, build, pre-check, compare with Fable.exe' }, { title: 'Gate', detail: 'the full gate of the lane' }],
}
const KITS = %s
const R = 'Read /tmp/claude-0/s/912842151751/scratchpad/swarm/RULES.md, then swarm/KITWORK.md there, and keep to both. S=/tmp/claude-0/s/912842151751/scratchpad.'
const strs = { type: 'array', items: { type: 'string' } }
const OUT = { type: 'object', required: ['kit', 'state', 'sha', 'rows', 'summary', 'changes', 'questions', 'logs'], properties: { kit: { type: 'string' }, state: { type: 'string', enum: ['ok', 'not_yet', 'waits_for_main', 'stopped'] },
  sha: { type: 'string' }, rows: { type: 'integer' }, summary: { type: 'string' }, changes: strs, questions: strs, logs: strs } }
const lane = async n => {
  const out = [], queue = KITS.filter(x => x.lane === n).map(k => ({ ...k, tries: 0 }))
  let idle = 0
  while (queue.length) {
    const k = queue.shift()
    k.tries++
    const last = idle >= queue.length
    const wait = k.after === '-' ? '' : `\\nFIRST ACTION: this kit may start only when kit ${k.after} has LANDED and landed.sh has ended for it; the file $S/swarm/landed/${k.after} exists then (main writes it). Look for it before you read anything else. ${last ? 'If it does not exist, wait for it with a background command for at most 60 minutes; if it is still not there, answer state not_yet and do nothing else.' : 'If it does not exist, answer state not_yet at once and do nothing else: other kits of the lane go first.'}`
    const head = `${R}\\n\\nKit ${k.kit}, lane ${k.lane}. Notes of main:\\n${k.note}${wait}`
    const tag = k.tries > 1 ? ` (${k.tries})` : ''
    let b = null
    if (k.mode === 'build') {
      b = await agent(`${head}\\n\\nSTEP: BUILD (KITWORK.md, points 1 to 6). No gate in this step.`, { label: `build:${k.kit}${tag}`, phase: 'Build', schema: OUT })
      if (b && b.state === 'not_yet') { idle++; if (k.tries < 12) queue.push(k); else out.push({ kit: k.kit, build: b, gate: null }); continue }
      idle = 0
      if (!b || b.state !== 'ok') { out.push({ kit: k.kit, build: b, gate: null }); continue }
    }
    const g = await agent(`${head}\\n\\nSTEP: GATE (KITWORK.md, points 7 to 9). ${b ? 'The build step answered: ' + JSON.stringify(b) : 'The kit is built and accepted by main (see the notes).'}`, { label: `gate:${k.kit}${tag}`, phase: 'Gate', schema: OUT })
    out.push({ kit: k.kit, build: b, gate: g })
  }
  return out
}
log(`${KITS.length} kits in two lanes`)
return (await parallel([() => lane(1), () => lane(2)])).flat()""" % json.dumps(kits))
