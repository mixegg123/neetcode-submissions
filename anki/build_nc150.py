"""Build the NC150 review page: 15 pages x 10 cards, each page mixing difficulties and topics.

Usage (from repo root): python3 -I anki/build_nc150.py OUTPUT.html
Reads the cards tagged nc150:: in anki/neetcode.tsv.
"""
import json
import math
import os
import random
import re
import sys

TSV = "anki/neetcode.tsv"
SRC_DIR = "Data Structures & Algorithms"
REPO = "https://github.com/mixegg123/neetcode-submissions/blob/main/"
PAGES, PER_PAGE = 15, 10
CAT_NAMES = {
    "arrays": "陣列與雜湊", "two-pointers": "雙指針", "sliding-window": "滑動視窗", "stack": "堆疊",
    "binary-search": "二分搜", "linked-list": "鏈結串列", "tree": "樹", "heap": "堆積",
    "backtracking": "回溯", "trie": "Trie", "graph": "圖", "advanced-graph": "進階圖",
    "dp-1d": "一維 DP", "dp-2d": "二維 DP", "greedy": "貪婪", "intervals": "區間",
    "math": "數學與幾何", "bit": "位元運算",
}
DIFF_ORDER = {"easy": 0, "medium": 1, "hard": 2}


def load_cards():
    cards = []
    for line in open(TSV, encoding="utf-8"):
        if line.startswith("#"):
            continue
        guid, front, back, tags = line.rstrip("\n").split("\t")
        tag = dict(t.split("::", 1) for t in tags.split() if "::" in t)
        if "nc150" not in tag:
            continue
        slug = tag["src"]
        title, _, question = front.partition(":")
        folder = os.path.join(SRC_DIR, slug)
        subs = sorted((f for f in os.listdir(folder) if f.endswith(".cpp")),
                      key=lambda f: int(re.search(r"\d+", f).group()))
        cards.append(dict(slug=slug, cat=tag["nc150"], d=tag["diff"], title=title, q=question,
                          back=back, pit="pitfall" in tags.split(), n=len(subs),
                          date=tag.get("date", ""),
                          problem="https://neetcode.io/problems/" + slug,
                          sol=REPO + SRC_DIR.replace(" ", "%20").replace("&", "%26")
                          + "/" + slug + "/" + subs[-1]))
    return cards


def paginate(cards):
    """Greedy spread: avoid repeating a topic on one page, keep each page's difficulty mix close
    to the overall ratio. Seeded, so the pages stay the same between builds."""
    rnd = random.Random(150)
    by_cat = {}
    for c in cards:
        by_cat.setdefault(c["cat"], []).append(c)
    cap = {d: math.ceil(sum(c["d"] == d for c in cards) / PAGES) for d in DIFF_ORDER}
    order = []
    for cat in sorted(by_cat, key=lambda k: -len(by_cat[k])):
        group = by_cat[cat][:]
        rnd.shuffle(group)
        order += group
    pages = [[] for _ in range(PAGES)]
    for c in order:
        def cost(p):
            same_cat = sum(x["cat"] == c["cat"] for x in p)
            same_d = sum(x["d"] == c["d"] for x in p)
            return same_cat * 100 + max(0, same_d + 1 - cap[c["d"]]) * 30 + len(p) + rnd.random()
        best = min((p for p in pages if len(p) < PER_PAGE), key=cost)
        best.append(c)
    for p in pages:
        rnd.shuffle(p)
        p.sort(key=lambda x: DIFF_ORDER[x["d"]])
    return pages


def main(out):
    cards = load_cards()
    assert len(cards) == PAGES * PER_PAGE, len(cards)
    pages = paginate(cards)
    for i, p in enumerate(pages, 1):
        cats = [c["cat"] for c in p]
        mix = "".join(c["d"][0].upper() for c in p)
        print(f"page {i:2}: {mix}  topics={len(set(cats))}")
    data = json.dumps({"pages": pages, "cats": CAT_NAMES}, ensure_ascii=False).replace("</", "<\\/")
    with open(out, "w", encoding="utf-8") as f:
        f.write(HTML.replace("__DATA__", data))
    print("wrote", out)


HTML = r"""<title>NC150 總複習</title>
<meta name="claude:search" content="NeetCode 150 題的翻卡複習頁,共 15 頁、每頁 10 張卡,每頁混合簡單、中等、困難題與不同主題。點卡片翻開答案,標記會了或還不熟,用頁碼或左右鍵翻頁。像 Anki 的閃卡練習本。">
<meta name="claude:viewport-fit-sides" content="cover">
<link rel="preconnect" href="https://fonts.googleapis.com">
<link href="https://fonts.googleapis.com/css2?family=Inter:wght@400;600&family=Noto+Sans+TC:wght@400;600;700&family=Space+Grotesk:wght@600;700&display=swap" rel="stylesheet">
<style>
:root{color-scheme:light dark;
--bg:light-dark(#ffffff,#0a0d18);--zone:light-dark(#eef2ff,#131a33);--ink:light-dark(#0b0d14,#e8ebf5);
--mute:light-dark(#4a5170,#9aa3c2);--line:light-dark(#d6dcf2,#26304f);--cob:#1240e0;--cob-ink:light-dark(#1240e0,#8aa4ff);
--easy:light-dark(#0f7a4a,#5fd39a);--med:light-dark(#a35a00,#f2b24c);--hard:light-dark(#c0263c,#ff7d8f);
--sans:Inter,"Noto Sans TC","PingFang TC","Microsoft JhengHei",system-ui,sans-serif;--disp:"Space Grotesk",Inter,"Noto Sans TC",sans-serif}
:root[data-theme=light]{color-scheme:light}:root[data-theme=dark]{color-scheme:dark}
*{box-sizing:border-box;min-width:0}
body{margin:0;background:var(--bg);color:var(--ink);font:16px/1.6 var(--sans);overflow-x:clip}
.pad{padding-left:max(5vw,16px,env(safe-area-inset-left,0px));padding-right:max(5vw,16px,env(safe-area-inset-right,0px))}
.wrap{max-width:1000px;margin:0 auto}
header{background:#1240e0;color:#fff;margin-top:calc(-1*env(safe-area-inset-top,0px));padding-top:calc(env(safe-area-inset-top,0px) + 28px);padding-bottom:22px}
h1{font:700 clamp(32px,6vw,48px)/1.05 var(--disp);margin:0}
.sub{margin:8px 0 0;opacity:.88;font-size:15px}
.prog{display:flex;align-items:center;gap:12px;margin-top:18px;font-size:14px}
.prog .track{flex:1;height:8px;background:rgba(255,255,255,.25);border-radius:4px;overflow:hidden;max-width:420px}
.prog .fill{height:100%;background:#e6ecff;width:0;transition:width .3s}
nav{position:sticky;top:env(safe-area-inset-top,0px);z-index:3;background:var(--bg);border-bottom:1px solid var(--line);padding-block:10px}
body::before{content:"";position:fixed;inset:0 0 auto 0;height:env(safe-area-inset-top,0px);background:var(--bg);z-index:4}
.pages{display:flex;gap:6px;overflow-x:auto;scrollbar-width:thin;padding-bottom:2px}
.pages button{flex:none;width:44px;height:44px;border-radius:8px;border:1px solid var(--line);background:var(--bg);color:var(--ink);font:600 15px var(--disp);cursor:pointer;position:relative}
.pages button.done{background:var(--zone);color:var(--cob-ink)}
.pages button.done::after{content:"";position:absolute;right:5px;top:5px;width:6px;height:6px;border-radius:50%;background:var(--easy)}
.pages button[aria-current=page]{background:var(--cob);border-color:var(--cob);color:#fff}
button:focus-visible,a:focus-visible{outline:3px solid var(--cob-ink);outline-offset:2px}
main{padding-block:24px 48px}
.phead{display:flex;flex-wrap:wrap;align-items:flex-end;justify-content:space-between;gap:12px 24px;margin-bottom:16px}
.phead h2{font:700 30px/1.1 var(--disp);margin:0}
.mix{display:flex;height:10px;border-radius:5px;overflow:hidden;width:220px;max-width:100%;margin-top:10px}
.mix span{display:block}.mix .e{background:var(--easy)}.mix .m{background:var(--med)}.mix .h{background:var(--hard)}
.legend{font-size:13px;color:var(--mute);margin-top:6px}
.tools{display:flex;gap:8px;flex-wrap:wrap}
.btn{min-height:44px;padding:0 16px;border-radius:8px;border:1px solid var(--line);background:var(--bg);color:var(--ink);font:600 15px var(--sans);cursor:pointer}
.btn.on{background:var(--zone);border-color:var(--cob-ink);color:var(--cob-ink)}
.btn:disabled{opacity:.4;cursor:default}
.topics{display:flex;flex-wrap:wrap;gap:6px;margin:0 0 18px}
.topics span{font-size:13px;padding:3px 10px;border-radius:999px;background:var(--zone);color:var(--mute)}
.cards{display:grid;gap:12px}
.card{border:1px solid var(--line);border-radius:12px;background:var(--bg);overflow:hidden}
.card.known{opacity:.62}
.face{display:block;width:100%;text-align:left;background:none;border:0;color:inherit;font:inherit;padding:16px 18px;cursor:pointer}
.meta{display:flex;flex-wrap:wrap;align-items:center;gap:6px 10px;font-size:13px;color:var(--mute);margin-bottom:6px}
.d{font-weight:600}.d.easy{color:var(--easy)}.d.medium{color:var(--med)}.d.hard{color:var(--hard)}
.pit{color:var(--hard);font-weight:600}
.title{font:600 19px/1.3 var(--disp);color:var(--ink)}
.q{margin-top:4px}
.hint{margin-top:8px;font-size:13px;color:var(--cob-ink);font-weight:600}
.back{background:var(--zone);padding:14px 18px 16px;border-top:1px solid var(--line)}
.back p{margin:0;line-height:1.75}
code{font:.9em ui-monospace,SFMono-Regular,Menlo,monospace;background:var(--bg);padding:1px 5px;border-radius:4px;overflow-wrap:anywhere}
.acts{display:flex;flex-wrap:wrap;align-items:center;gap:8px;margin-top:12px}
.acts .btn{min-height:40px;font-size:14px}
.acts .yes.on{background:var(--easy);border-color:var(--easy);color:#fff}
.acts .no.on{background:var(--hard);border-color:var(--hard);color:#fff}
.acts a{font-size:14px;color:var(--cob-ink);font-weight:600;padding:8px 4px}
.foot{display:flex;justify-content:space-between;gap:12px;margin-top:24px}
.foot .btn{flex:1;max-width:220px}
.empty{padding:28px;text-align:center;color:var(--mute);border:1px dashed var(--line);border-radius:12px}
@media(prefers-reduced-motion:reduce){*{transition:none!important}}
</style>
<header class="pad"><div class="wrap">
<h1>NC150 總複習</h1>
<p class="sub">15 頁、每頁 10 題。每頁混合不同難度和主題,先想答案,再翻開對照。</p>
<div class="prog"><div class="track"><div class="fill" id="fill"></div></div><span id="progtxt"></span></div>
</div></header>
<nav class="pad"><div class="wrap"><div class="pages" id="pages" aria-label="頁碼"></div></div></nav>
<main class="pad"><div class="wrap">
<div class="phead">
<div><h2 id="ptitle"></h2><div class="mix" id="mix"></div><div class="legend" id="legend"></div></div>
<div class="tools"><button class="btn" id="openall" type="button">全部翻開</button><button class="btn" id="onlyweak" type="button">只看還不熟</button></div>
</div>
<div class="topics" id="topics"></div>
<div class="cards" id="cards"></div>
<div class="foot"><button class="btn" id="prev" type="button">← 上一頁</button><button class="btn" id="next" type="button">下一頁 →</button></div>
</div></main>
<script>
{
const DATA = __DATA__;
const P = DATA.pages, CATS = DATA.cats;
const DN = {easy: "簡單", medium: "中等", hard: "困難"};
const KEY = "nc150-review-v1";
const load = () => { try { return JSON.parse(localStorage.getItem(KEY)) || {}; } catch (e) { return {}; } };
const st = Object.assign({mark: {}, page: 0}, load());
const save = () => { try { localStorage.setItem(KEY, JSON.stringify(st)); } catch (e) {} };
const open = new Set();
let openAll = false, onlyWeak = false;
const $ = id => document.getElementById(id);
const all = P.flat();

function fromHash() {
  const m = location.hash.match(/^#p(\d+)$/);
  if (m && +m[1] >= 1 && +m[1] <= P.length) st.page = +m[1] - 1;
}

function renderNav() {
  $("pages").innerHTML = P.map((p, i) => {
    const done = p.every(c => st.mark[c.slug] === 1);
    return `<button type="button" data-p="${i}" class="${done ? "done" : ""}"${i === st.page ? ' aria-current="page"' : ""} aria-label="第 ${i + 1} 頁">${i + 1}</button>`;
  }).join("");
  const known = all.filter(c => st.mark[c.slug] === 1).length;
  const weak = all.filter(c => st.mark[c.slug] === 0).length;
  $("fill").style.width = (known / all.length * 100) + "%";
  $("progtxt").textContent = `會了 ${known} / ${all.length}` + (weak ? `,還不熟 ${weak}` : "");
  const cur = $("pages").querySelector('[aria-current="page"]');
  if (cur) cur.scrollIntoView({block: "nearest", inline: "center"});
}

function renderPage() {
  const p = P[st.page];
  $("ptitle").textContent = `第 ${st.page + 1} 頁`;
  const cnt = {easy: 0, medium: 0, hard: 0};
  p.forEach(c => cnt[c.d]++);
  $("mix").innerHTML = ["easy", "medium", "hard"].map(d => `<span class="${d[0]}" style="width:${cnt[d] * 10}%"></span>`).join("");
  $("legend").textContent = `簡單 ${cnt.easy} · 中等 ${cnt.medium} · 困難 ${cnt.hard}`;
  $("topics").innerHTML = [...new Set(p.map(c => c.cat))].map(c => `<span>${CATS[c]}</span>`).join("");
  const list = onlyWeak ? p.filter(c => st.mark[c.slug] !== 1) : p;
  $("cards").innerHTML = list.length ? list.map(card).join("") : '<div class="empty">這一頁都會了。換下一頁,或關掉「只看還不熟」。</div>';
  $("prev").disabled = st.page === 0;
  $("next").disabled = st.page === P.length - 1;
  $("openall").classList.toggle("on", openAll);
  $("onlyweak").classList.toggle("on", onlyWeak);
}

function card(c) {
  const shown = openAll || open.has(c.slug);
  const m = st.mark[c.slug];
  return `<article class="card${m === 1 ? " known" : ""}">
<button class="face" type="button" data-flip="${c.slug}" aria-expanded="${shown}">
<div class="meta"><span class="d ${c.d}">${DN[c.d]}</span><span>${CATS[c.cat]}</span><span>提交 ${c.n} 次</span>${c.pit ? '<span class="pit">有易錯點</span>' : ""}</div>
<div class="title">${c.title}</div><div class="q">${c.q}</div>
${shown ? "" : '<div class="hint">先想,再點開答案</div>'}
</button>
${shown ? `<div class="back"><p>${c.back}</p>
<div class="acts"><button class="btn yes${m === 1 ? " on" : ""}" type="button" data-mark="1" data-s="${c.slug}">會了</button><button class="btn no${m === 0 ? " on" : ""}" type="button" data-mark="0" data-s="${c.slug}">還不熟</button>
<a href="${c.problem}" target="_blank" rel="noopener">題目</a><a href="${c.sol}" target="_blank" rel="noopener">我的解答</a></div></div>` : ""}
</article>`;
}

function go(i) {
  if (i < 0 || i >= P.length) return;
  st.page = i; open.clear(); save();
  try { history.replaceState(null, "", "#p" + (i + 1)); } catch (e) {}
  renderNav(); renderPage();
  window.scrollTo({top: 0});
}

document.addEventListener("click", e => {
  const pb = e.target.closest("[data-p]");
  if (pb) return go(+pb.dataset.p);
  const mk = e.target.closest("[data-mark]");
  if (mk) {
    const s = mk.dataset.s, v = +mk.dataset.mark;
    if (st.mark[s] === v) delete st.mark[s]; else st.mark[s] = v;
    save(); renderNav(); renderPage(); return;
  }
  const fl = e.target.closest("[data-flip]");
  if (fl) { const s = fl.dataset.flip; open.has(s) ? open.delete(s) : open.add(s); renderPage(); }
});
$("prev").onclick = () => go(st.page - 1);
$("next").onclick = () => go(st.page + 1);
$("openall").onclick = () => { openAll = !openAll; open.clear(); renderPage(); };
$("onlyweak").onclick = () => { onlyWeak = !onlyWeak; renderPage(); };
document.addEventListener("keydown", e => {
  if (e.target.closest("input,textarea")) return;
  if (e.key === "ArrowLeft") go(st.page - 1);
  if (e.key === "ArrowRight") go(st.page + 1);
});
window.addEventListener("hashchange", () => { fromHash(); go(st.page); });
fromHash();
renderNav(); renderPage();
}
</script>
"""

if __name__ == "__main__":
    main(sys.argv[1])
