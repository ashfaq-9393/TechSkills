# TechSkills Learning Plan (v1 — Living Blueprint)

Status: **ACTIVE & FLEXIBLE** — Built for **1–2 hours/day max, 6 days/week (1 flexible day off)**.

> **Living Plan Note:** Nothing here is locked forever. Anytime you want to add a topic, skip something, or change the order, we update this file and keep moving smoothly.

---

## 1. Core Rules (Keep It Simple, Practical & Fun)

```mermaid
flowchart TD
    S[Start topic from zero] --> L[1. Short theory: simple words,<br/>real example, and diagram]
    L --> T1[2. Your turn first:<br/>sketch or write rough idea]
    T1 --> H[3. Hands-on lab or app:<br/>build, run, test, and break it]
    H --> T2[4. Check & fix together]
    T2 --> T3[5. Save simple .md notes<br/>with official source links]
    T3 --> C{End of chapter?}
    C -->|No| G[Push daily work to GitHub]
    C -->|Yes| M[Make 1 short chapter summary<br/>99-chapter-summary.md]
    M --> T5[Log weekly score + 15-min<br/>soft-skills task]
    T5 --> G
```

### Simple Rules We Follow Every Day
- **Very simple English always.** Short sentences. Common, everyday words. If we use a hard tech word, we explain it in plain English right away.
- **Minimum theory, maximum practice.** Keep theory short and clear—only what you need to start. Spend most of your time building, clicking, testing, and seeing things work.
- **Think first, then ask.** Write your own rough idea or sketch before asking AI for help.
- **Assume zero knowledge.** We start every new topic from scratch with easy examples and visual diagrams.
- **Official sources only.** Every fact comes from official docs listed in `SOURCES.md` (with links inside your notes)—never random blogs.
- **Build folders step by step.** We do **not** create all `.md` files today. We create each folder and file only when we reach that topic.
- **One short recap per chapter.** At the end of every chapter, we create one short `99-chapter-summary.md` so you can open it months later and remember everything in 5 minutes.
- **Flexible anytime.** Want to add a new topic or slow down? We adjust the plan right away without stress.
- **Daily GitHub push.** Every day ends by pushing your new notes and lab files to `ashfaq-9393/TechSkills`.
- **Honest answers.** If I am not sure about something, I will tell you clearly and check official docs before writing it down.

---

## 2. Daily Time & Weekly Routine

- **Daily limit:** **1 to 2 hours max/day** (never takes your whole day).
- **Weekly pace:** **6 days/week** + **1 flexible day off** (Sunday or any day you pick).
- **Speed:** **~16 weeks** total, guided by understanding—not calendar pressure.

### Typical 6-Day Week (1–2 hrs/day)
| Day | What you do |
|---|---|
| **Day 1** | Short theory (from zero) + diagram + your first rough attempt |
| **Days 2–4** | Hands-on coding or interactive app practice + daily GitHub push |
| **Day 5** | Try breaking things to see what fails + clean up notes + GitHub push |
| **Day 6** | Write `99-chapter-summary.md` + 15-min soft skills + self-score + push |
| **1 Day Off** | Full rest day (any day you choose) |

```mermaid
gantt
    title 16-Week Flexible Path (6 Days/Week, 1-2 Hrs/Day)
    dateFormat  YYYY-MM-DD
    section Basics
    Week 0: HTTP, APIs, Python venv, Tools :w0, 2026-12-14, 7d
    section Phase 1: System Design
    Design basics, DBs, Cache, Queues      :p1, after w0, 28d
    Project 1: URL Shortener + Analytics   :pr1, after p1, 7d
    section Phase 2: DevOps
    Docker Compose, CI/CD, Grafana, Drills :p2, after pr1, 28d
    Project 2: Containerized Service + CI  :pr2, after p2, 7d
    section Phase 3: ML, RAG & Agents
    ML Basics, Hybrid RAG, Agents, Evals   :p3, after pr2, 28d
    Project 3: Personal Notes RAG Agent    :pr3, after p3, 14d
```

*(Dates are just a rough guide—we move at your speed.)*

---

## 3. Useful Apps & Tools (For Visual & Fun Learning)

When a topic is not just coding, we use real apps so you can *see* and *play* with it:

| What you are learning | App / Tool to use | Free Guide | Why it helps |
|---|---|---|---|
| **Drawing system diagrams** | **Excalidraw** (web or VS Code) | *System Design Primer* (GitHub) | Drawing boxes and arrows helps your brain remember. |
| **Testing APIs & traffic** | **Bruno** (or **Postman**), **hey** / **k6** | *MDN HTTP Guide* | Click to send requests and watch speed change under load. |
| **Viewing Databases & Cache** | **DB Browser for SQLite**, **Redis Insight** | *SQLite & Redis Official Docs* | See your tables and cached keys live with your own eyes. |
| **Containers & Dashboards** | **Docker Desktop**, **GitHub Actions**, **Grafana** | *Docker Official Docs* | Watch live logs, green/red checks, and real graphs. |
| **Seeing how ML learns** | **TensorFlow Playground** (website) | *Google ML Crash Course* | Click buttons in your browser to watch ML learn and overfit. |
| **Running Local AI & Tracing** | **Ollama + Open WebUI**, **Arize Phoenix** | *Anthropic Agents Guide* | Chat with your own `.md` notes free and see every agent step. |
| **Remembering what you learned** | **Obsidian** (open `TechSkills/` folder) + **Anki** | — | Turns all your `.md` notes into a connected visual map. |

---

## 4. What We Will Learn (Step by Step)

### Week 0: Starting Basics (1 Week)
Goal: Run Python safely, build a tiny API, and set up your visual note tools.

| Days | Topic | Hands-on / App | What you save |
|---|---|---|---|
| 1–3 | How the web works (HTTP, APIs, JSON, ports) + Python `venv` | Run a tiny Python API locally; test it in **Bruno**/**Postman** | Simple HTTP picture + commands note |
| 4–6 | Notes & Git practice | Open `TechSkills/` in **Obsidian**, draw a test diagram in **Excalidraw**, push to GitHub | `99-chapter-summary.md` |

---

### Phase 1: System Design (Weeks 1–4 + Project 1)
Goal: Design a system simply, test how fast or slow it is, and explain your choices.

| Week | Topic | Hands-on / App | What you save |
|---|---|---|---|
| 1 | Planning size & speed (users, requests/sec, response time) | Hit your Week 0 API with **hey** or **k6** and watch response time | 1-page planning & math note |
| 2 | Databases: SQL vs NoSQL (when to use which) | Run queries on SQLite and a key-value store; view tables in **DB Browser** | Simple comparison table (3 trade-offs) |
| 3 | Caching (saving answers for speed + when data gets old) | Add local Redis in front of a slow query; watch keys in **Redis Insight** | Cache diagram + one bug example |
| 4 | Load balancers, rate limits & background queues | Run 2 local API copies behind a proxy; test a simple rate limit & task queue | **Excalidraw** diagram + `99-chapter-summary.md` |

**5-Step Design Template (used in Project 1):**

```mermaid
flowchart LR
    A[1. What it must do<br/>and how fast] --> B[2. Size & traffic<br/>rough math]
    B --> C[3. Simple box<br/>diagram]
    C --> D[4. Where it can<br/>slow down]
    D --> E[5. Choices made<br/>& what can break]
```

#### Project 1 (Week 5): **URL Shortener + Click Stats API**
- **What it shows:** Speed/size math, SQL vs NoSQL choice, Redis cache + expiry, rate limiting, load test proof, and a clear `README.md`.

---

### Phase 2: DevOps & Containers (Weeks 6–9 + Project 2)
Goal: Pack an app cleanly, auto-test it on GitHub, watch live graphs, and fix broken apps.

| Week | Topic | Hands-on / App | What you save |
|---|---|---|---|
| 6 | Docker & **Docker Compose** (running app + DB + cache together) | Write a `Dockerfile` + `docker-compose.yml`; view logs in **Docker Desktop** | Simple `Dockerfile` + Compose diagram |
| 7 | Auto-testing (CI/CD with **GitHub Actions**) | Add a workflow that runs tests automatically every time you `git push` | `.github/workflows/` file + stage diagram |
| 8 | Watching your app (logs, metrics & alerts) | Run **Prometheus + Grafana** locally to watch traffic & trigger an alert | Dashboard screenshot + 3 alert notes |
| 9 | Fix-it drill (something breaks, you find why) | Break a running container on purpose and fix it using logs & Grafana | 1-page incident note + `99-chapter-summary.md` |

#### Project 2 (Week 10): **Containerized Service with Auto-Tests & Graphs**
- **Upgrades Project 1.**
- **What it shows:** Multi-container setup (Docker Compose), automatic GitHub Actions tests, live Prometheus/Grafana dashboard, and a troubleshooting guide in `README.md`.

---

### Phase 3: ML Basics, Modern RAG & Agents (Weeks 11–14 + Project 3)
Goal: Understand ML simply, build an AI that answers from your own notes, build a safe agent, and test if it actually works.

| Week | Topic | Hands-on / App | What you save |
|---|---|---|---|
| 11 | ML basics (training, testing, overfitting) | Play in **TensorFlow Playground**, then run a tiny Python `scikit-learn` script | Simple ML flow diagram + test notes |
| 12 | Modern **Hybrid RAG** (search by meaning + exact words + source links) | Try **Ollama + Open WebUI** on your `.md` notes, then build a Python RAG script | RAG diagram + bad-chunk bug example |
| 13 | **AI Agents** (giving AI tools, **MCP**, and stop rules) | Build a tiny Python agent with 2 tools + a max-steps limit; view steps in **Arize Phoenix** | Agent loop diagram + safety rules note |
| 14 | **Testing AI** (checking if answers & sources are right) | Run a Python test script over 10–15 questions and check pass/fail scores | Scorecard + `99-chapter-summary.md` |

#### Project 3 (Weeks 15–16): **Your Own Tech-Notes AI Assistant**
- **Combines all 3 phases.**
- **What it shows:** Reads *your own* `TechSkills/` `.md` notes and chapter summaries, answers with real source links (Hybrid RAG), uses tools safely with stop rules, shows traces in Phoenix, passes an automated test suite, and runs inside Docker with GitHub Actions!

---

### Soft Skills (15 Minutes/Week on Day 6)
Saved separately in `soft-skills/`:
- **Every week:** Explain what you built this week in 3 simple sentences.
- **After each project:** Practice a 5-minute plain-English walkthrough of your project.

---

## 5. Weekly Check (Are You Improving?)

Every Day 6, give yourself a score from **1 to 5** in `progress/weekly-scores.md`:

| Check | Week 1 | Week 5 | Week 10 | Week 16 |
|---|---|---|---|---|
| I tried writing my own idea before asking AI | | | | |
| I ran and tested the hands-on lab myself | | | | |
| I can explain one choice in simple words without notes | | | | |
| I found and fixed one problem myself | | | | |
| My `99-chapter-summary.md` helps me recall fast | | | | |

---

## 6. Folder Structure (Created Step by Step)

We create folders **only when we start them**:

```
TechSkills/
  learning-plan-v1.md               # This flexible plan
  SOURCES.md                        # Approved official websites list
  00-foundations/                   # Created in Week 0
  phase-1-system-design/            # Created step by step in Weeks 1–4
  phase-2-devops/                   # Created step by step in Weeks 6–9
  phase-3-ml-rag-agents/            # Created step by step in Weeks 11–14
  projects/                         # Created during project weeks
  soft-skills/                      # 15-min/week plain-English practice
  progress/
    weekly-scores.md                # Your weekly 1–5 scores
```
