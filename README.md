# Bioinformatics Algorithms in C++

A collection of classic string algorithms and data structures implemented in C++, developed as part of a practical bioinformatics course (AlDaBi). Each module is self-contained with its own implementation, tests, and Makefile.

---

## Modules

### 01 — Horspool Pattern Matching
Boyer-Moore-Horspool algorithm for exact string matching. Builds a shift table from the pattern and uses it to skip alignments efficiently.

**Key concepts:** shift tables, bad-character heuristic, wildcard extension

**Files:** `aufgabe1.h`, `aufgabe1.cpp`, `aufgabe1_main.cpp`, `aufgabe1_test.cpp`

---

### 02 — Suffix Array
Construction and binary-search-based querying of a suffix array. Built using a comparison-sort approach; supports exact pattern matching in *O(m log n)*.

**Key concepts:** suffix arrays, binary search on sorted suffixes, lexicographic ordering

**Files:** `aufgabe2.hpp`, `aufgabe2.cpp`, `aufgabe2_main.cpp`, `aufgabe2_test.cpp`

---

### 03 — Sequence Alignment (Needleman-Wunsch / Smith-Waterman)
Global alignment via Needleman-Wunsch and local alignment via Smith-Waterman, both with traceback to recover the aligned sequences.

**Key concepts:** dynamic programming, scoring matrices (match/mismatch/gap), traceback

**Files:** `Alignment.hpp`, `Alignment.cpp`, `aufgabe3_main.cpp`, `aufgabe3_test.cpp`

---

### 04 — BLAST Neighborhood Generation
Generates the neighborhood of all *w*-mers in a query sequence — all words whose alignment score against the *w*-mer exceeds a threshold *T*. Supports PAM120 and BLOSUM62 scoring matrices, with optional OpenMP parallelism.

**Key concepts:** BLAST seeding, substitution matrices, word-size *w*, threshold *T*, multithreading

**Data files:** `blosum62`, `pam120`

**Files:** `BLAST_Neighborhood.hpp`, `BLAST_Neighborhood.cpp`, `a4_util.h/.cpp`

---

### 05 — Q-Gram Index
A hash-based index over a DNA text (alphabet Σ = {A, C, G, T}) using counting sort for construction and a rolling hash (bitmasking) for efficient query lookup. Supports texts up to 2³² characters, *q* up to 13.

**Key concepts:** q-gram index, counting sort, rolling hash, DNA alphabet encoding

**Files:** `QGramIndex.hpp`, `QGramIndex.cpp`, `a5_util.hpp/.cpp`

---

### 06 — Aho-Corasick Trie
Multi-pattern string matching using an Aho-Corasick automaton: builds suffix links and output links to scan a text for all occurrences of multiple patterns in a single pass.

**Key concepts:** trie construction, suffix links, output links, linear-time multi-pattern search

**Files:** `ACTrie.hpp` (header-only interface)

---

### 07 — Push-Down Automaton (RNA Hairpin)
A push-down automaton (PDA) that recognises RNA hairpin structures and balanced bracket sequences. Implements configurable production rules for two languages.

**Key concepts:** PDA, stack-based automaton, RNA secondary structure, formal languages

**Files:** `PDA.hpp`, `PDA.cpp`, `aufgabe7_main.cpp`

---

## Build

Each module has its own `Makefile`. From within a module directory:

```bash
make        # build main binary
make test   # build and run tests (where available)
make clean  # remove compiled artifacts
```

**Compiler requirements:** C++17, GCC or Clang. Module 04 supports optional OpenMP (`-fopenmp`).

---

## Language & Standard
- C++17
- STL only (no external dependencies)
- OpenMP optional (module 04)
