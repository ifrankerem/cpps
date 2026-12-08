<div align="center">

# ⚙️ C++ Modules 00–09

**The 42 C++ piscine, complete — from namespaces and classes to templates, STL containers and the Ford-Johnson sort.**

![Language](https://img.shields.io/badge/language-C%2B%2B-00599C?style=flat-square&logo=c%2B%2B)
![Standard](https://img.shields.io/badge/C%2B%2B-98-00599C?style=flat-square)
![Build](https://img.shields.io/badge/build-make-427819?style=flat-square)
![Modules](https://img.shields.io/badge/modules-10%2F10-success?style=flat-square)
![Stars](https://img.shields.io/github/stars/ifrankerem/cpps?style=flat-square)

</div>

---

## 📋 Table of Contents

- [About](#-about)
- [Module Map](#-module-map)
- [Getting Started](#-getting-started)
- [Conventions](#-conventions)
- [Layout](#-layout)
- [Evaluation Material](#-evaluation-material)
- [What I Learned](#-what-i-learned)
- [Author](#-author)

---

## 📖 About

Ten modules that rebuild C++ from scratch the hard way: no STL until module 08,
hand-written classes, manual memory, and a compiler that only says
`-Wall -Wextra -Werror -std=c++98`. Each module is its own directory with its
own exercises, and the subject PDF is kept wherever the curriculum ships one.

The first half (00–06) is about the object model: classes, references,
operators, inheritance, polymorphism, exceptions and casts. The second half
(07–09) is about generic code: function and class templates, iterator-based
algorithms, container adapters, and finally real programs built on the STL.

---

## 🗺 Module Map

| Module | Focus | Exercises |
|---|---|---|
| `cpp00` | namespaces, classes, member functions, `std::iostream` | ex00–ex01 |
| `cpp01` | memory allocation, references vs pointers, file streams, pointers to members | ex00–ex06 |
| `cpp02` | ad-hoc polymorphism, operator overloading, fixed-point numbers, Orthodox Canonical Form | ex00–ex03 |
| `cpp03` | inheritance — single, multiple and diamond cases | ex00–ex02 |
| `cpp04` | subtype polymorphism, abstract classes, interfaces, deep copies | ex00–ex02 |
| `cpp05` | exceptions, `try` / `catch` / `throw`, nested exception types | ex00–ex03 |
| `cpp06` | scalar conversion, serialization, `static_cast`, `dynamic_cast`, `reinterpret_cast` | ex00–ex02 |
| `cpp07` | function templates, class templates, `Array<T>` with a separate `.tpp` | ex00–ex02 |
| `cpp08` | templated containers, iterators, algorithms — `easyfind`, `Span`, `MutantStack` | ex00–ex02 |
| `cpp09` | STL in practice — `BitcoinExchange` (`std::map`), `RPN` (`std::stack`), `PmergeMe` | ex00–ex02 |

### Module 09 at a glance

| Exercise | Program | Container | What it does |
|---|---|---|---|
| ex00 | `btc` | `std::map` | Reads a price database and an input file, prints `value × rate` for the closest earlier date, validates dates (leap years included) and values. |
| ex01 | `RPN` | `std::stack` | Evaluates a Reverse Polish Notation expression of single-digit operands. |
| ex02 | `PmergeMe` | `std::vector` + `std::deque` | Sorts a sequence of positive integers with the Ford-Johnson merge-insertion algorithm, Jacobsthal insertion order and `lower_bound`, and times both containers. |

---

## 🚀 Getting Started

```bash
git clone git@github.com:ifrankerem/cpps.git
cd cpps/cpp09/ex02
make
./PmergeMe 3 5 9 7 4
```

Every exercise is self-contained and carries its own `Makefile` with the usual
`all`, `clean`, `fclean` and `re` targets.

---

## 🧾 Conventions

- `-std=c++98` — no C++11 conveniences: no `auto`, no range-for, no `nullptr`.
- **Orthodox Canonical Form** on every class: default constructor, copy
  constructor, copy assignment operator, destructor.
- No STL containers or `<algorithm>` before module 08; from then on they are
  the point.
- Header guards against double inclusion; each class gets a header plus an
  implementation file, templates live in `.hpp` / `.tpp`.
- The build must run clean under `-Wall -Wextra -Werror`.

---

## 🗂 Layout

```
cpps/
├── cpp00/  namespaces, classes, stdio streams
├── cpp01/  memory, references, files, pointers to members
├── cpp02/  ad-hoc polymorphism, operators, fixed point
├── cpp03/  inheritance
├── cpp04/  abstract classes and interfaces
├── cpp05/  exceptions
├── cpp06/  casts + en.subject.pdf
├── cpp07/  templates + en.subject.pdf
├── cpp08/  templated containers, iterators, algorithms + en.subject.pdf
├── cpp09/  STL: BitcoinExchange, RPN, PmergeMe
└── evals/  evaluation sheets, test inputs, PmergeMe visualizer
```

---

## 🧪 Evaluation Material

The `evals/` folder collects what helps during a defense:

- `42evalhub/`, `school21/` — evaluation sheets for modules 06–09.
- `cpp09_tests.txt` — ready-to-run test commands for every module 09 exercise,
  with the expected result next to each line. Run them all from `cpp09/` with
  `bash -v ../evals/cpp09_tests.txt`.
- `pmergeme_jacobsthal.html` — a browser visualizer of the Ford-Johnson
  insertion order. Open it locally to step through the algorithm.

---

## 🧠 What I Learned

- Where a reference and a pointer actually differ, and which one the situation wants.
- Why the Orthodox Canonical Form exists, and what breaks without it.
- How virtual dispatch is implemented — vtables versus explicit `this`.
- Treating a failed `dynamic_cast` as a design smell rather than a bug.
- Why template definitions must be visible where they are instantiated.
- How container adapters hide, and expose, the container underneath.
- Choosing a container by its complexity guarantees, not by habit.
- Minimizing comparisons with Ford-Johnson and the Jacobsthal sequence.

---

## 👤 Author

**İrfan Kerem Arslan** — [@ifrankerem](https://github.com/ifrankerem)

---

## 📄 License

Built for the **42 Common Core** C++ modules. Shared for learning and portfolio purposes.

---

## 🙏 Acknowledgements

- [awesome-readme](https://github.com/matiassingers/awesome-readme) — structure inspiration for this README
