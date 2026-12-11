# TechSkills Learning Plan (v1 — Approved Blueprint)

Status: **ACTIVE BLUEPRINT** — Updated for **1–2 hours/day max, 6 days/week (1 flexible day off)**, hands-on practice, visual/interactive apps, and daily GitHub progress.

---

## 1. Core Rules & Learning Workflow

Every study session follows this loop:

```mermaid
flowchart TD
    S[Start topic from zero<br/>assume no prior knowledge] --> L[1. Theory: clear definitions,<br/>examples, and visual diagrams]
    L --> T1[2. Your attempt: sketch in Excalidraw<br/>or write rough notes first]
    T1 --> H[3. Hands-on lab / interactive app:<br/>build, run, test, and break it]
    H --> T2[4. Critique & fix:<br/>review results together]
    T2 --> T3[5. Save detailed .md notes,<br/>commands, and lab code step by step]
    T3 --> C{End of chapter?}
    C -->|No| G[Commit & push daily<br/>notes and labs to GitHub]
    C -->|Yes| M[Create 1 minimized chapter<br/>summary .md for fast recall]
    M --> T5[Log weekly score + 15-min<br/>soft-skills task]
    T5 --> G
```

### Non-Negotiable Rules
- **Think first, always.** No AI answer until you write your own attempt (even a rough sketch or bullet list).
- **Theory + Hands-on (practical first).** Every topic starts with clear definitions and visual diagrams, then spends most of the session building, running, testing, or exploring real tools you can use day-to-day.
- **Beginner-first depth.** Assume zero prior knowledge on every new topic. Explanations use plain English, concrete examples, step-by-step workflows, and diagrams (Mermaid, Excalidraw, or tables).
- **Build the repo step by step.** Never pre-generate all markdown files upfront. Create folders, `.md` notes, and `labs/` only as we study each topic.
- **One minimized summary per chapter.** A chapter can have 1, 2, or many detailed `.md` files. At the end of each chapter, we distill everything into a single `99-chapter-summary.md` so you can open it months later and remember everything fast.
- **Daily GitHub commit loop.** Every study day ends by committing and pushing your new notes, diagrams, and lab code to GitHub (`ashfaq-9393/TechSkills`).
- **Honest answers.** If something is uncertain or needs verification, I will say "I am not sure" and show how we verify it together.

---

## 2. Schedule & Weekly Rhythm

- **Daily time cap:** **1 to 2 hours max per day** (never stuck all day).
- **Weekly pace:** **6 study days/week** + **1 flexible day off** (Sunday or any day you choose).
- **Total duration:** **~16 weeks** (milestone-paced: we move forward when you truly understand a chapter, never rushing just to beat a calendar).

### Typical 6-Day Study Week (1–2 hrs/day)
| Study Day | Focus |
|---|---|
| **Day 1** | Theory from zero + visual diagrams (Excalidraw/Mermaid) + your first attempt |
| **Days 2–4** | Hands-on lab / interactive app practice (build, test, break, fix) + daily GitHub push |
| **Day 5** | Edge cases, failure drill, and polishing detailed `.md` notes + GitHub push |
| **Day 6** | Write `99-chapter-summary.md` + 15-min soft-skills exercise + weekly self-score + push |
| **1 Day Off** | Flexible rest day (any day of the week) |

```mermaid
gantt
    title 16-Week Practical Learning Path (6 Days/Week, 1-2 Hrs/Day)
    dateFormat  YYYY-MM-DD
    section Foundations
    Week 0: HTTP, APIs, Python venv, Tools :w0, 2026-12-14, 7d
    section Phase 1: System Design
    Requirements, DBs, Caching, LB/Queues  :p1, after w0, 28d
    Project 1: URL Shortener + Analytics   :pr1, after p1, 7d
    section Phase 2: DevOps
    Docker Compose, CI/CD, Grafana, Drills :p2, after pr1, 28d
    Project 2: Containerized Service + CI  :pr2, after p2, 7d
    section Phase 3: ML, RAG & Agents
    ML Basics, Hybrid RAG, Agents, Evals   :p3, after pr2, 28d
    Project 3: Personal Notes RAG Agent    :pr3, after p3, 14d
```

Note: Dates above are placeholders starting Dec 14, 2026; we advance strictly by understanding and completed labs.

---

## 3. Recommended Interactive Apps & Resources

Whenever a topic is conceptual or visual rather than pure coding, we use real tools so you *see* and *remember* how things work:

| Area | Interactive App / Tool | Free Reference Resource | How it helps you remember |
|---|---|---|---|
| **Architecture Sketching** | **Excalidraw** (web or VS Code ext) | *System Design Primer* (GitHub), *ByteByteGo* diagrams | Drawing boxes & flows by hand builds visual memory fast. |
| **API & Load Testing** | **Bruno** (or **Postman**), **hey** / **k6** | *MDN HTTP Overview* | Visually fire API requests, inspect headers, and watch latency under traffic. |
| **Databases & Caching** | **DB Browser for SQLite** / **DBeaver**, **Redis Insight** | *Use The Index, Luke* | Inspect tables, query plans, and watch Redis cache keys & TTLs live. |
| **DevOps & Monitoring** | **Docker Desktop**, **GitHub Actions**, **Prometheus + Grafana** | *Docker Getting Started* | Visual container logs, live CI/CD runs, and real metric graphs/alerts. |
| **ML Intuition** | **TensorFlow Playground** (`playground.tensorflow.org`) | *3Blue1Brown Neural Networks* (YouTube) | Tweak layers/data in the browser and *watch* overfitting happen visually. |
| **Local LLMs, RAG & Agents** | **Ollama** + **Open WebUI**, **Arize Phoenix** (or **Langfuse**) | *Anthropic "Building Effective Agents"*, *DeepLearning.AI* short courses | Run local AI free, test RAG on your `.md` notes, and trace every agent step. |
| **Anti-Forgetting System** | **Obsidian** (opened on `TechSkills/`) + **Anki** | — | Visual graph of your `.md` notes + spaced-repetition recall from summaries. |

---

## 4. Detailed Curriculum & Hands-On Labs

### Week 0: Foundations Ramp-Up (1 Week)
Goal: Comfortably run Python environments, local APIs, and your visual/note-taking workflow.

| Days | Topic | Hands-on lab / App | Written deliverable |
|---|---|---|---|
| 1–3 | HTTP, REST APIs, JSON, ports, and Python `venv` | Run a tiny Python FastAPI/Flask server locally; hit endpoints using **Bruno**/**Postman** | Plain-English HTTP request/response diagram + commands note |
| 4–6 | Visual note-taking & Git workflow | Connect **Obsidian** to `TechSkills/`, draw your first diagram in **Excalidraw**, practice commit/push | `99-chapter-summary.md` for Week 0 |

---

### Phase 1: System Design (Weeks 1 to 4 + Project 1)
Goal: Design a system on paper, test its core bottlenecks hands-on, and defend trade-offs.

| Week | Topic | Hands-on lab / Interactive App | Written deliverable |
|---|---|---|---|
| 1 | Requirements & capacity math (QPS, latency, storage) | Load-test your Week 0 endpoint with **hey** or **k6** and observe p50/p95 latency | 1-page requirements & capacity math sheet |
| 2 | Databases: SQL vs NoSQL, indexes, trade-offs | Query SQLite and a key-value/NoSQL store; inspect tables & indexes in **DB Browser / DBeaver** | Decision table with 3 concrete trade-offs |
| 3 | Caching & invalidation (TTL, cache-aside, write-through) | Put local Redis in front of a slow query; watch keys & hits/misses in **Redis Insight** and trigger a stale-cache bug | Cache layer diagram + failure case note |
| 4 | Load balancers, rate limiting & async queues | Run 2 local API instances behind Nginx/Caddy or a Python proxy; add a simple rate limiter & background task queue | Architecture sketch in **Excalidraw** + `99-chapter-summary.md` |

**5-Part ADR Template (used for designs and Project 1):**

```mermaid
flowchart LR
    A[1. Requirements<br/>latency, throughput,<br/>consistency] --> B[2. Capacity<br/>estimates]
    B --> C[3. High-level<br/>diagram]
    C --> D[4. Deep dive &<br/>bottlenecks]
    D --> E[5. Trade-offs &<br/>failure modes]
```

#### Milestone Project 1 (Week 5 Sprint): **URL Shortener + Analytics API**
- **Built after Phase 1 foundations.**
- **What it highlights:** Requirements & capacity math, SQL vs NoSQL schema choice, Redis cache hit/miss + invalidation, rate limiting, load-test results, and a full 5-part ADR in `README.md`.

---

### Phase 2: DevOps & Containers (Weeks 6 to 9 + Project 2)
Goal: Package multi-container apps, automate tests with CI/CD, monitor metrics/logs, and debug failures.

| Week | Topic | Hands-on lab / Interactive App | Written deliverable |
|---|---|---|---|
| 6 | Docker & **Docker Compose** (images, volumes, multi-container) | Write a `Dockerfile` + `docker-compose.yml` (API + DB + Redis); inspect logs & stats in **Docker Desktop** | Annotated `Dockerfile` + Compose diagram |
| 7 | CI/CD pipelines (build, lint, test, push) | Build a **GitHub Actions** workflow that runs automated tests and builds your image on every push | Working `.github/workflows/` file + stage diagram |
| 8 | Monitoring: structured logs, metrics & alerts | Wire up **Prometheus + Grafana** (via Docker Compose) to watch request rate, errors, and latency + trigger a test alert | Dashboard screenshot + 3 alert rules & why each exists |
| 9 | Live incident drill (break & fix) | Break a running container stack on purpose (bad env var, port conflict, DB down) and diagnose via logs & Grafana | 1-page incident postmortem + `99-chapter-summary.md` |

```mermaid
flowchart LR
    Code[Code commit] --> Build[GitHub Actions: Build & Test]
    Build --> Compose[Docker Compose: Run Stack]
    Compose --> Watch[Prometheus & Grafana]
    Watch -->|alert| Fix[Diagnose Logs & Fix]
    Fix --> Code
```

#### Milestone Project 2 (Week 10 Sprint): **Production-Ready Containerized Service**
- **Built after Phase 2 foundations** (upgrades Project 1).
- **What it highlights:** Multi-container `docker-compose.yml` (API + DB + Redis), automated GitHub Actions CI/CD pipeline, structured JSON logs, Prometheus/Grafana dashboard + alert rules, and an incident runbook in `README.md`.

---

### Phase 3: ML Foundations, Modern RAG & Agentic AI (Weeks 11 to 14 + Project 3)
Goal: Understand ML intuitively, build a grounded hybrid RAG system, orchestrate safe tool-calling agents, and measure quality with real evals.

| Week | Topic | Hands-on lab / Interactive App | Written deliverable |
|---|---|---|---|
| 11 | ML basics: features, train/test split, overfitting | Experiment visually in **TensorFlow Playground**, then train & intentionally overfit/fix a tiny `scikit-learn` model in Python | ML workflow diagram + overfitting fix note |
| 12 | Modern **Hybrid RAG** (chunking, embeddings + BM25, citations) | Run **Ollama + Open WebUI** on your `.md` notes, then build a Python RAG script (Chroma/Qdrant + hybrid search + source citations) | RAG flow diagram + chunking failure case |
| 13 | **Agentic AI** (structured tool calling, **MCP**, state, stop rules) | Build a Python agent with 2 tools, a max-steps stop rule, and human-in-the-loop check; trace every step in **Arize Phoenix** / **Langfuse** | Agent loop diagram + safety/stop rules note |
| 14 | **AI Evaluation** (retrieval quality + LLM-as-judge) | Write an automated eval script over 10–15 test questions measuring retrieval recall + answer accuracy & citations | Eval scorecard + `99-chapter-summary.md` |

```mermaid
flowchart LR
    Q[User Question] --> H[Hybrid Retrieve<br/>BM25 + Vector]
    H --> A[Agent Loop<br/>Tools + MCP + Stop Rule]
    A --> C[Grounded Answer<br/>with Citations]
    C --> E[Automated Eval<br/>Retrieval + Accuracy]
```

#### Milestone Project 3 (Weeks 15–16 Sprint): **Personal Tech-Notes RAG & Agent Assistant**
- **Built after Phase 3 foundations** (combines all 3 phases!).
- **What it highlights:** Indexes *your own* `TechSkills/` `.md` notes and `99-chapter-summary.md` files, uses Hybrid RAG + citations, a tool-calling agent with strict stop rules, traced in Phoenix/Langfuse, scored by an automated eval suite, and packaged with Docker Compose + GitHub Actions CI.

---

### Soft-Skills Track (Separate, 15 Minutes/Week on Day 6)
Stored separately in `soft-skills/` so technical chapters stay clean:
- **Weekly:** Write a 3-sentence standup update or 5-minute plain-English explanation of what you built this week.
- **End of each phase:** Record or write a 10-minute architecture walkthrough defending your project's trade-offs against a skeptical reviewer.

---

## 5. Progress Tracking (Anti-Forgetting & Thinking Check)

Each week (Day 6), score yourself **1 to 5** in `progress/weekly-scores.md`:

| Skill | Week 1 | Week 5 | Week 10 | Week 16 |
|---|---|---|---|---|
| I wrote my own attempt before asking AI | | | | |
| I built/tested the hands-on lab myself | | | | |
| I explained a trade-off without looking at notes | | | | |
| I diagnosed a failure case on my own | | | | |
| My `99-chapter-summary.md` lets me recall the week in 5 mins | | | | |

If **"I wrote my own attempt first"** stays low, we slow down and adjust—we never skip the rule.

---

## 6. Repository Layout (Built Step by Step)

Folders and `.md` files are **never** pre-generated upfront. They are created one by one as we learn:

```
TechSkills/
  learning-plan-v1.md               # This living blueprint
  00-foundations/                   # Created in Week 0
    01-http-and-apis.md
    labs/
    99-chapter-summary.md
  phase-1-system-design/            # Created step by step in Weeks 1–4
    01-requirements-and-math/
      01-what-is-system-design.md
      labs/
      99-chapter-summary.md
    02-databases/
    03-caching/
    04-load-balancing-and-queues/
  phase-2-devops/                   # Created step by step in Weeks 6–9
  phase-3-ml-rag-agents/            # Created step by step in Weeks 11–14
  projects/                         # Created during project sprints
    01-url-shortener-api/
    02-devops-service/
    03-notes-rag-agent/
  soft-skills/                      # 15-min/week communication practice
  progress/
    weekly-scores.md                # Weekly self-scores
```
