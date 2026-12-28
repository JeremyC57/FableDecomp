export const meta = {
  name: 'wrong-copy-research-three',
  description: 'Cause and proved cure of the wrong copies: one agent per batch, then one critical reader per batch',
  phases: [{ title: 'Research', detail: 'one agent per batch' }, { title: 'Review', detail: 'a second agent reads every draft critically' }],
}
const CP = '/tmp/claude-0/s/912842151751/scratchpad/tmp1/cp'
const batches = typeof args === 'string' ? JSON.parse(args) : args
const SCH = { type: 'object', required: ['batch', 'rows', 'check_says', 'cured', 'open', 'new_causes', 'notes'], properties: {
  batch: { type: 'string' }, rows: { type: 'number' }, check_says: { type: 'string', description: 'last line of check.py, unchanged' }, cured: { type: 'number' }, open: { type: 'number' },
  new_causes: { type: 'array', items: { type: 'string' }, description: 'only what the cookbook does not have: recognise, cure, model row' }, notes: { type: 'string' } } }
const REV = { type: 'object', required: ['batch', 'looked_at', 'refused', 'mended', 'check_says', 'notes'], properties: {
  batch: { type: 'string' }, looked_at: { type: 'number' }, refused: { type: 'array', items: { type: 'string' }, description: 'row: reason' }, mended: { type: 'array', items: { type: 'string' }, description: 'row: what' }, check_says: { type: 'string' }, notes: { type: 'string' } } }
// three batches at a time, each with its reader
const three = async (B, f, g) => { const out = []; await parallel([0, 1, 2].map(i => async () => { for (const b of B.filter((_, j) => j % 3 === i)) { const r = await f(b); out.push(r ? await g(r, b) : { failed: b }) } })); return out }
const res = await three(batches,
  b => agent(`Read ${CP}/BRIEF.md completely (the addendum counts), then ${CP}/COOKBOOK.md, and do the research for batch ${b} (${CP}/in/${b}.tsv). Be honest about what is not solved. Do not start other agents. Return the structured report.`, { label: b, phase: 'Research', schema: SCH }),
  (r, b) => agent(`Read ${CP}/BRIEF.md (with the addendum) and ${CP}/COOKBOOK.md. Another agent answered batch ${b}: ${CP}/out/${b}.jsonl, drafts in ${CP}/out/drafts/, changed headers in ${CP}/out/drafts/inc_${b}/. Its report: ${JSON.stringify(r)}
You are the critical reader. Read the difference between every draft and its source (\`. ${CP}/../cps/env.sh; python3 ${CP}/dd.py ROW ..\`, and diff the changed headers against $W). Refuse what breaks the rules: a cure that only hides the copy, a faked or shortened body, an invented class, an inline control that is not needed or lacks its marker line, a header change that others see by default, a claim about retail without evidence, lost comments. Mend what is quickly mended (prove it with try.py; for a host also hosttest.py); otherwise set the row to "open" with the reason in "left". For each "wrong-name" and "home-wrong" check the evidence again yourself. For "open" rows look whether the cookbook or CURES.tsv now has the cure, and try it (at most three trials each). Finish with \`python3 ${CP}/check.py ${b}\` in portions until 0 problems. Change nothing outside ${CP}/out. Do not start other agents.`, { label: 'review ' + b, phase: 'Review', schema: REV }).then(v => ({ research: r, review: v })))
return res