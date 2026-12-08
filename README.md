<div align="center">

<h1><code>#include&lt;seg_tree&gt;</code></h1>

<p><b>ICPC 2026 Season Record</b></p>

<p>
  <a href="https://github.com/zhenzheHz"><img src="https://github.com/zhenzheHz.png?size=96" width="56" height="56" alt="zhenzheHz"></a>&nbsp;&nbsp;
  <a href="https://github.com/mysh212"><img src="https://github.com/mysh212.png?size=96" width="56" height="56" alt="mysh212"></a>&nbsp;&nbsp;
  <a href="https://github.com/RainYang731"><img src="https://github.com/RainYang731.png?size=96" width="56" height="56" alt="RainYang731"></a>
</p>

<sub>
  <a href="https://github.com/zhenzheHz">zhenzheHz</a> ·
  <a href="https://github.com/mysh212">mysh212</a> ·
  <a href="https://github.com/RainYang731">RainYang731</a>
</sub>

</div>

## Official Contests

| Date | Contest | Rank | Solved | Penalty | Result | Codebook |
| :-- | :-- | --: | --: | --: | :-- | :-: |
| 2026-09-19 | TOPC | 29 | 5 / 12 | 329 | Silver Medal | — |
| 2026-10-03 | NCPC Preliminary | 30 | 3 / 6 | 376 | Advanced | [PDF](<Codebook(NCPC Pre).pdf>) |
| 2026-10-18 | NCPC Final | 23 | 3 / 14 | 428 | Honorable Mention | [PDF](<Codebook(NCPC Final).pdf>) |
| 2026-11-29 | Codewars | 19 | 13 / 18 | 753 | — | — |
| 2026-12-11 | ICPC Asia Danang | — | — | — | — | [PDF](<Codebook(Danang).pdf>) |
| 2026-12-13 | ICPC Asia Yunlin | — | — | — | — | — |

## Virtual Contests

| Date | Contest | Est. Rank | Solved | Penalty |
| :-- | :-- | --: | --: | --: |
| 2026-10-15 | ICPC 2023 Taoyuan | — | 8 / 13 | — |
| 2026-10-22 | ICPC 2025 Manila | — | 4 / 13 | — |
| 2026-10-29 | ICPC 2025 Jakarta | 17 | 5 / 13 | 498 |
| 2026-11-05 | ICPC 2024 Yokohama | 44 | 5 / 12 | 723 |
| 2026-11-12 | ICPC 2025 Yokohama | 38 | 4 / 12 | 594 |
| 2026-11-26 | ICPC 2024 Jakarta | 30 | 5 / 13 | 1084 |
| 2026-12-03 | ICPC 2023 Jakarta | 41 | 4 / 13 | 665 |

## Repository

```text
.
├── README.md
├── Codebook(<contest>).pdf     codebook used at each contest
└── Templates/                  codebook source, one folder per topic
    ├── Basic/                  default template, debug.h, vimrc, macros
    ├── DataStructure/          DSU, segment trees, treap, K-D tree, LCT
    ├── Dynamic Programming/    knapsack, LIS, bitmask / digit / SOS DP
    ├── Flow/                   Dinic, MCMF, Hopcroft-Karp, KM, Gomory-Hu
    ├── Game Theory/            Sprague-Grundy, classic games
    ├── Geometry/               2D primitives, circles, convex hull
    ├── Graph/                  shortest paths, SCC, 2-SAT, MST variants
    ├── Math/                   number theory, combinatorics, NTT, Gauss
    ├── Sequence/               Mo's, CDQ, meet in the middle
    ├── String/                 KMP, Z, Manacher, Aho-Corasick, hashing
    ├── Tree/                   binary lifting, HLD, centroid, diameter
    └── tex/                    LaTeX sources for the PDF
```

<details>
<summary><b>Building the codebook</b></summary>

<br>

Requires XeLaTeX (MacTeX / TeX Live).

```bash
cd Templates/tex
latexmk -xelatex icpc_codebook_nophoto.tex
```

</details>
