import sys, html.parser


class P(html.parser.HTMLParser):
    def __init__(s):
        super().__init__()
        s.rows = []
        s.row = None
        s.cell = None
        s.skip = 0

    def handle_starttag(s, t, a):
        if t in ('script', 'style'):
            s.skip += 1
        if t == 'tr':
            s.row = []
        if t in ('td', 'th') and s.row is not None:
            s.cell = ''

    def handle_endtag(s, t):
        if t in ('script', 'style'):
            s.skip -= 1
        if t in ('td', 'th') and s.cell is not None:
            s.row.append(' '.join(s.cell.split()))
            s.cell = None
        if t == 'tr' and s.row:
            s.rows.append(s.row)
            s.row = None

    def handle_data(s, d):
        if s.cell is not None and not s.skip:
            s.cell += d


p = P()
p.feed(open(sys.argv[1], encoding='utf-8', errors='replace').read())
open(sys.argv[2], 'w').write('\n'.join('\t'.join(r) for r in p.rows) + '\n')
print(sys.argv[2], len(p.rows))
