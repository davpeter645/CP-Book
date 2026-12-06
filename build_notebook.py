import hashlib
import html
import re
from pathlib import Path
from pygments import highlight
from pygments.formatters import HtmlFormatter
from pygments.lexers import BashLexer, CppLexer, PythonLexer, TextLexer
import weasyprint

TITLE = "DAVPE CP-Book"
ROOT_DIR = Path(".")
OUTPUT_PDF = "davpe_cp-book.pdf"

SECTIONS = [
    ("templates", "Templates & Setup"),
    ("data_structures", "Data Structures"),
    ("graphs", "Graphs"),
    ("number_theory", "Number Theory"),
    ("strings", "Strings"),
    ("geometry", "Geometry"),
]

EXTENSIONS = {".cpp", ".h", ".hpp", ".py", ".sh", ".vimrc"}


def compute_code_hash(code: str) -> str:
    """Считает 6-символьный MD5-хеш кода без комментариев и пробелов."""
    code = re.sub(r"/\*.*?\*/", "", code, flags=re.DOTALL)
    code = re.sub(r"//.*", "", code)
    cleaned = re.sub(r"\s+", "", code)
    return hashlib.md5(cleaned.encode("utf-8")).hexdigest()[:6]


def get_lexer(ext: str):
    return {
        ".cpp": CppLexer(),
        ".h": CppLexer(),
        ".hpp": CppLexer(),
        ".py": PythonLexer(),
        ".sh": BashLexer(),
    }.get(ext.lower(), TextLexer())


CSS_STYLE = """
@page {
    size: A4 landscape;
    margin: 12mm 9mm 9mm 9mm;
    @top-left {
        content: "%s";
        font-family: 'DejaVu Sans', sans-serif;
        font-size: 9pt;
        font-weight: bold;
        color: #1e293b;
    }
    @top-right {
        content: "Page " counter(page) " of " counter(pages);
        font-family: 'DejaVu Sans', sans-serif;
        font-size: 9pt;
        font-weight: bold;
        color: #1e293b;
    }
}

body {
    font-family: 'DejaVu Sans', sans-serif;
    font-size: 9pt;
    color: #0f172a;
    margin: 0;
    padding: 0;
    column-count: 2;
    column-gap: 8mm;
    column-rule: 0.5pt solid #cbd5e1;
}

.toc {
    break-inside: avoid;
    background-color: #f8fafc;
    border: 0.6pt solid #cbd5e1;
    border-radius: 3pt;
    padding: 6pt 8pt;
    margin-bottom: 10pt;
}

.toc h2 {
    font-size: 11pt;
    margin: 0 0 5pt 0;
    color: #0f172a;
    border-bottom: 0.8pt solid #94a3b8;
    padding-bottom: 2pt;
}

.toc-section {
    margin-bottom: 4pt;
    font-size: 8.5pt;
    line-height: 1.35;
}

.toc-links a {
    color: #1d4ed8;
    text-decoration: none;
}

.toc-links a::after {
    content: " (p." target-counter(attr(href), page) ")";
    color: #64748b;
    font-size: 7.5pt;
}

.section-title {
    font-size: 11.5pt;
    font-weight: bold;
    color: #1e3a8a;
    border-bottom: 1.2pt solid #1e3a8a;
    margin: 10pt 0 6pt 0;
    padding-bottom: 1.5pt;
    break-after: avoid;
}

.file-block {
    margin-bottom: 9pt;
}

/* Короткие файлы (до ~35 строк) не разрываются между колонками */
.file-block.keep-together {
    break-inside: avoid;
}

.file-header {
    background-color: #e2e8f0;
    padding: 2.5pt 5pt;
    display: flex;
    justify-content: space-between;
    align-items: center;
    border-left: 2.5pt solid #1d4ed8;
    border-radius: 0 2pt 2pt 0;
    break-after: avoid;
}

.file-name {
    font-weight: bold;
    font-size: 9pt;
    color: #0f172a;
}

.file-meta {
    font-family: 'DejaVu Sans Mono', monospace;
    font-size: 7.5pt;
    color: #475569;
}

.highlight pre {
    font-family: 'DejaVu Sans Mono', 'Consolas', monospace;
    font-size: 8.2pt;
    line-height: 1.32;
    margin: 3pt 0 0 2pt;
    white-space: pre-wrap;
    word-break: normal;
    overflow-wrap: break-word;
    tab-size: 4;
}
""" % html.escape(TITLE)


def build_pdf() -> None:
    # Тема 'friendly' даёт чёткую, контрастную подсветку даже на ч/б лазерном принтере
    formatter = HtmlFormatter(style="friendly", nowrap=False)
    pygments_css = formatter.get_style_defs(".highlight")

    toc_html = ['<div class="toc"><h2>Contents</h2>']
    body_html = []

    for folder_name, section_title in SECTIONS:
        folder_path = ROOT_DIR / folder_name
        if not folder_path.exists() or not folder_path.is_dir():
            continue

        files = sorted(
            f for f in folder_path.iterdir()
            if f.is_file() and f.suffix.lower() in EXTENSIONS
        )
        if not files:
            continue

        links = []
        for file_path in files:
            file_id = f"file_{folder_name}_{file_path.stem}"
            links.append(f'<a href="#{file_id}">{html.escape(file_path.name)}</a>')

        toc_html.append(
            f'<div class="toc-section"><b>{html.escape(section_title)}:</b> '
            f'<span class="toc-links">{", ".join(links)}</span></div>'
        )

        body_html.append(f'<div class="section-title">{html.escape(section_title)}</div>')

        for file_path in files:
            raw_code = file_path.read_text(encoding="utf-8")
            lines_count = len(raw_code.splitlines())
            code_hash = compute_code_hash(raw_code)
            highlighted_code = highlight(raw_code, get_lexer(file_path.suffix), formatter)
            file_id = f"file_{folder_name}_{file_path.stem}"
            keep_cls = " keep-together" if lines_count <= 35 else ""

            body_html.append(f"""
            <div class="file-block{keep_cls}" id="{file_id}">
                <div class="file-header">
                    <span class="file-name">{html.escape(file_path.name)}</span>
                    <span class="file-meta">{code_hash} &middot; {lines_count} lines</span>
                </div>
                {highlighted_code}
            </div>
            """)

    toc_html.append("</div>")

    full_html = f"""<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<style>
{CSS_STYLE}
{pygments_css}
</style>
</head>
<body>
{"".join(toc_html)}
{"".join(body_html)}
</body>
</html>
"""

    weasyprint.HTML(string=full_html).write_pdf(OUTPUT_PDF)
    print(f"[+] Generated {OUTPUT_PDF}")


if __name__ == "__main__":
    build_pdf()
