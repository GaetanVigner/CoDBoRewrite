"""Same seconds in both arms: each launch's diagnostics-off periods (elapsed s from the log's first line) binned in
10 s windows; per window the arms' medians; per launch the mean over a window range, then a rank test across launches.
    python same_seconds.py <runs.txt> <logs dir> [from_s to_s]"""
import re, sys, statistics as st, datetime as dt, math, os
runs, logs = sys.argv[1], sys.argv[2]
lo, hi = (int(sys.argv[3]), int(sys.argv[4])) if len(sys.argv) > 4 else (90, 150)
T = re.compile(r'^\[(\d{4}-\d\d-\d\d \d\d:\d\d:\d\d\.\d+)\]')
P = re.compile(r'Any360: ([\d.]+) FPS with the diagnostics off.*?10% low ([\d.]+) FPS, 1% low ([\d.]+) FPS')
def periods(path):
    t0, out = None, []
    for l in open(path, encoding='utf-8', errors='replace'):
        m = T.match(l)
        if not m: continue
        t = dt.datetime.strptime(m.group(1), '%Y-%m-%d %H:%M:%S.%f')
        t0 = t0 or t
        p = P.search(l)
        if p: out.append(((t - t0).total_seconds(), *map(float, p.groups())))
    return out
arms = {}
for l in open(runs, encoding='utf-8-sig'):
    m = re.match(r'=== (\w+) \((\S+)\)(.*)', l.strip())
    if not m or 'DISTURBED' in m.group(3) or 'EARLY' in m.group(3): continue
    arms.setdefault(m.group(1), []).append(periods(os.path.join(logs, m.group(2))))
def window(ps, a, b, k): return [p[k] for p in ps if a <= p[0] < b]
print(f'clean launches: ' + ', '.join(f'{a} {len(v)}' for a, v in arms.items()))
print('window   ' + '  '.join(f'{a:>22}' for a in arms) + '   (median over launches of fps / p10 / p1)')
for w in range(0, 160, 10):
    cells = []
    for a, ls in arms.items():
        vals = [[st.mean(window(ps, w, w + 10, k)) for ps in ls if window(ps, w, w + 10, k)] for k in (1, 2, 3)]
        cells.append('/'.join(f'{st.median(v):6.1f}' if v else '     -' for v in vals))
    print(f'{w:3}-{w+10:3}s  ' + '  '.join(f'{c:>22}' for c in cells))
def ranktest(x, y):
    allv = sorted([(v, 0) for v in x] + [(v, 1) for v in y]); n1, n2 = len(x), len(y)
    r = sum(i + 1 for i, (v, g) in enumerate(allv) if g == 0); u = r - n1 * (n1 + 1) / 2
    return (u - n1 * n2 / 2) / math.sqrt(n1 * n2 * (n1 + n2 + 1) / 12)
names = list(arms)
for k, label in ((1, 'fps'), (2, '10% low'), (3, '1% low')):
    per = {a: [st.mean(window(ps, lo, hi, k)) for ps in ls if window(ps, lo, hi, k)] for a, ls in arms.items()}
    if len(names) == 2 and all(per[a] for a in names):
        print(f'{lo}-{hi} s {label}: ' + ', '.join(f'{a} mean {st.mean(per[a]):.1f} (launches {", ".join(f"{v:.1f}" for v in per[a])})' for a in names)
              + f'; z {names[0]} vs {names[1]} {ranktest(per[names[0]], per[names[1]]):+.2f}')
