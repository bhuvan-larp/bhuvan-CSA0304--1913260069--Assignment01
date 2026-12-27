#!/usr/bin/env python3
"""Build report/CSA03_Assignment1_Report.pdf from the task folders.

usage: python report/build_report.py --name "Your Name" --reg "Your Reg No"
Needs: pip install reportlab     (run run_all.py first)
"""
import argparse, glob, os, re
from xml.sax.saxutils import escape
from reportlab.lib import colors
from reportlab.lib.pagesizes import A4
from reportlab.lib.styles import getSampleStyleSheet, ParagraphStyle
from reportlab.lib.units import mm
from reportlab.platypus import (SimpleDocTemplate, Paragraph, Spacer, Table, TableStyle,
                                Preformatted, PageBreak, Image)

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ap = argparse.ArgumentParser()
ap.add_argument("--name", default="______________________")
ap.add_argument("--reg", default="______________________")
args = ap.parse_args()

ss = getSampleStyleSheet()
body = ParagraphStyle("b", parent=ss["BodyText"], fontSize=10, leading=13)
cell = ParagraphStyle("c", parent=body, fontSize=8.5, leading=11)
WIDTH = A4[0] - 30 * mm

def inline(s):
    s = escape(s)
    s = re.sub(r"`([^`]+)`", r'<font face="Courier">\1</font>', s)
    return re.sub(r"\*\*([^*]+)\*\*", r"<b>\1</b>", s)

def mono(text):
    longest = max([len(x) for x in text.split("\n")] + [1])
    size = max(4.5, min(7.5, WIDTH / (longest * 0.6)))
    st = ParagraphStyle("m", fontName="Courier", fontSize=size, leading=size * 1.2,
                        backColor=colors.HexColor("#f3f4f6"), borderPadding=4,
                        spaceBefore=4, spaceAfter=8)
    return Preformatted(text, st)

def table(rows):
    n = len(rows[0])
    weight = [max(6, min(45, max(len(r[i]) for r in rows))) for i in range(n)]
    widths = [WIDTH * w / sum(weight) for w in weight]
    data = [[Paragraph(inline(c), cell) for c in r] for r in rows]
    t = Table(data, colWidths=widths, repeatRows=1)
    t.setStyle(TableStyle([("GRID", (0, 0), (-1, -1), 0.4, colors.grey),
                           ("BACKGROUND", (0, 0), (-1, 0), colors.HexColor("#dbe4f0")),
                           ("VALIGN", (0, 0), (-1, -1), "TOP")]))
    return [t, Spacer(1, 6)]

def markdown(path):
    lines = open(path, encoding="utf-8").read().split("\n")
    out, i, para = [], 0, []
    def flush():
        if para:
            out.append(Paragraph(inline(" ".join(para)), body))
            out.append(Spacer(1, 4))
            para.clear()
    while i < len(lines):
        ln = lines[i]
        if ln.startswith("```"):
            flush(); j = i + 1
            while not lines[j].startswith("```"):
                j += 1
            out.append(mono("\n".join(lines[i + 1:j]))); i = j
        elif ln.startswith("|"):
            flush(); rows = []
            while i < len(lines) and lines[i].startswith("|"):
                if not re.match(r"^\|[-:| ]+\|$", lines[i]):
                    rows.append([c.strip() for c in lines[i].strip("|").split("|")])
                i += 1
            out += table(rows); continue
        elif ln.startswith("# "):
            flush(); out.append(Paragraph(inline(ln[2:]), ss["Heading3"]))
        elif ln.startswith("- "):
            flush(); out.append(Paragraph(inline(ln[2:]), body, bulletText="\u2022"))
        elif not ln.strip():
            flush()
        else:
            para.append(ln)
            if ln.startswith("**"):
                flush()
        i += 1
    flush()
    return out

def clipped(text, limit=90):
    L = text.rstrip().split("\n")
    if len(L) > limit:
        L = L[:limit - 25] + [f"... ({len(L) - limit} lines omitted, full text in output.txt) ..."] + L[-25:]
    return "\n".join(x if len(x) <= 140 else x[:137] + "..." for x in L)

env = os.path.join(ROOT, "environment.txt")
story = [Spacer(1, 60 * mm),
         Paragraph("CSA03 Data Structures - Assignment 1 (CO1)", ss["Title"]),
         Paragraph("Unit I: Basics, ADT, Arrays, Recursion and Performance Analysis", ss["Heading3"]),
         Spacer(1, 12),
         Paragraph(f"Name: {escape(args.name)}", body),
         Paragraph(f"Register number: {escape(args.reg)}", body),
         Paragraph("GitHub repository: ______________________", body),
         Spacer(1, 12),
         mono(open(env).read() if os.path.exists(env) else "Run run_all.py first."),
         PageBreak()]

TITLES = ["Data, Data Objects and Data Structures: Hostel Mess Billing",
          "Abstract Data Types: Hospital OPD Token Queue",
          "Realization of an ADT in C: Text Editor Undo History",
          "Classification of Data Structures: Smart Campus Data",
          "Arrays: Cinema Seat Booking and a Sparse Fault Grid",
          "Recursion: Backup Scheduling and Archive Checks",
          "Performance Analysis: Exam Result Lookup"]

for q, qdir in enumerate(sorted(glob.glob(os.path.join(ROOT, "Q[1-7]_*"))), 1):
    story.append(Paragraph(f"Question {q}: {TITLES[q - 1]}", ss["Heading1"]))
    for n in range(1, 13):
        folder = os.path.join(qdir, f"task{n:02d}")
        if n in (1, 5, 9):
            block = {1: "Implementation", 5: "Design and Analysis", 9: "Experimental Investigation"}[n]
            story.append(Paragraph(block, ss["Heading2"]))
        story += markdown(os.path.join(folder, "README.md"))
        spec = os.path.join(folder, "queue_spec.txt")
        if os.path.exists(spec):
            story.append(mono(open(spec).read().rstrip()))
        out = os.path.join(folder, "output.txt")
        if os.path.exists(out):
            story.append(mono(clipped(open(out).read(), 45 if n <= 4 else 90)))
        plot = os.path.join(folder, "plot.png")
        if os.path.exists(plot):
            story.append(Image(plot, width=WIDTH * 0.85, height=WIDTH * 0.85 * 560 / 900))
    if q < 7:
        story.append(PageBreak())

def footer(c, d):
    c.setFont("Helvetica", 8)
    c.drawRightString(A4[0] - 15 * mm, 8 * mm, f"Page {d.page}")

pdf = os.path.join(ROOT, "report", "CSA03_Assignment1_Report.pdf")
SimpleDocTemplate(pdf, pagesize=A4, leftMargin=15 * mm, rightMargin=15 * mm,
                  topMargin=14 * mm, bottomMargin=14 * mm,
                  title="CSA03 Assignment 1").build(story, onFirstPage=footer, onLaterPages=footer)
print("wrote", pdf)
