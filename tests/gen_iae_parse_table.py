# Parse the IAE 2026 "TRUE AYANAMSA FOR 5h 29m" table (p. 419) from the PDFKit text dump made by
# tests/gen_iae_pdfpages.swift: four columns, every 3 days from 2026 Jan 1, May 1, Aug 29 and Dec 27.
# Emits "JD(listed date 0h UT) ayanamsa_arcsec ISO-date" lines for tests/gen_iae_ayanamsa.sh.
import re, sys, datetime
t = open(sys.argv[1], encoding='utf-8').read()
sec = t[t.index('TRUE AYANAMSA FOR 5h 29m'):t.index('Mean Ayanamsa= 23')]
rows = [l for l in sec.split('\n') if len(re.findall(r'\b24 1[34] \d\d\.\d\b', l)) == 4]
starts = [datetime.date(2026, 1, 1), datetime.date(2026, 5, 1), datetime.date(2026, 8, 29), datetime.date(2026, 12, 27)]
assert len(rows) == 41, len(rows)
for k, l in enumerate(rows):
    for c, (d, m, s) in enumerate(re.findall(r'\b(24) (1[34]) (\d\d\.\d)\b', l)):
        day = starts[c] + datetime.timedelta(days=3 * k)
        print('%.1f %.1f %s' % (day.toordinal() + 1721424.5, int(d) * 3600 + int(m) * 60 + float(s), day.isoformat()))
