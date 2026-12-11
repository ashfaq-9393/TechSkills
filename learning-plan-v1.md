# Learning Plan v1 (Draft for Your Review)

Status: DRAFT v1. Nothing here is final until you approve it.

---

## Part A: Review of the Gemini Plan

### What is good

| Strength | Why it matters |
|---|---|
| Socratic rule ("ask for your attempt first") | You think before you get an answer. This directly fixes the problem you described. |
| ADR / System Design Spec format | A repeatable thinking template. |
| Phase order (design, then DevOps, then ML/RAG) | Builds on itself. |
| Adversarial review ("what breaks at 100x?") | Trains judgment, not just memory. |

### What is missing or wrong

```mermaid
flowchart LR
    G[Gemini Plan] --> A[Good: Socratic rules]
    G --> B[Gap: no timeline]
    G --> C[Gap: no daily routine]
    G --> D[Conflict: soft skills<br/>banned in one prompt,<br/>required by you]
    G --> E[Gap: no way to measure<br/>if your thinking improved]
    G --> F[Issue: written as AI<br/>system prompts, not as<br/>a plan for YOU]
```

1. **No timeline.** There is no start, end, or weekly goal.
2. **No measure of progress.** Nothing shows whether your thinking is actually getting stronger.
3. **Soft skills conflict.** Prompt 1 says "Keep soft skills out." Prompt 2 is a full soft-skills coach. You want both, so we need a clear split.
4. **Written for an AI, not for you.** The prompts tell Claude how to behave. They do not tell you what to do each day.
5. **Phase 3 is too broad.** "ML, RAG, and Agentic AI" is three topics. Each needs its own small milestones.
6. **No rule against over-relying on AI tools.** Your main problem is dependence, so the plan needs an explicit "think first" rule for every session.

---

## Part B: Refined Plan v1

### Core rules (apply to every session)

```mermaid
flowchart TD
    S[Start topic from zero<br/>assume no prior knowledge] --> L[1. Theory: clear definitions,<br/>examples, and visual diagrams]
    L --> T1[2. Your attempt: sketch<br/>or plan before coding]
    T1 --> H[3. Hands-on lab: build,<br/>run, test, and break it]
    H --> T2[4. Critique & fix:<br/>review results together]
    T2 --> T3[5. Save notes, commands,<br/>and lab code step by step]
    T3 --> C{End of chapter?}
    C -->|No| G[Commit & push daily<br/>notes and labs to GitHub]
    C -->|Yes| M[Create 1 minimized chapter<br/>summary .md for fast recall]
    M --> T5[Log progress in<br/>weekly-scores.md]
    T5 --> G
```

Rules:
- **Think first, always.** No AI answer until you have written your own attempt, even a rough one.
- **Theory + Hands-on (practical first).** Every topic starts with clear theoretical definitions and diagrams, then spends most of the session on **hands-on practice**—writing, running, testing, and breaking small real things you can use day-to-day.
- **Beginner-first depth.** Assume zero prior knowledge on a new topic. Every concept gets detailed, plain-English explanations, concrete examples, a clear workflow, and visual diagrams (Mermaid, ASCII, or tables) until you are confident.
- **Build the repo step by step.** Never pre-generate all markdown files upfront. Create `.md` files and small lab folders only as we learn each topic so the repo grows naturally.
- **One minimized summary per chapter.** A chapter can have 1, 2, or many detailed `.md` files. At the end of each chapter, we distill everything into a single minimized `.md` file so you can open it later and instantly remember the whole chapter.
- **Daily GitHub commit loop.** At the end of each session, commit and push your new `.md` notes, lab code, and summaries to GitHub so your work is tracked day-to-day.
- **Honest answers.** I will say "I am not sure" when I am not sure, and mark anything that needs verification.

### Timeline (assumes about 1 hour per day, 5 days per week)

```mermaid
gantt
    title 12-Week Learning Path
    dateFormat  YYYY-MM-DD
    section Phase 1: System Design
    Fundamentals and first ADR        :p1a, 2026-12-14, 14d
    Capacity estimation and caching   :p1b, after p1a, 14d
    section Phase 2: DevOps
    Containers and CI/CD              :p2a, after p1b, 14d
    Monitoring and deployment         :p2b, after p2a, 14d
    section Phase 3: ML and Agents
    ML basics and RAG                 :p3a, after p2b, 14d
    Agentic AI and evaluation         :p3b, after p3a, 14d
```

Note: the dates are placeholders. We will set real dates after your review.

### Phase 1: System Design (Weeks 1 to 4)

Goal: you can design a system on paper, test its core parts hands-on, and defend the trade-offs.

| Week | Topic | Hands-on lab (practical) | Written deliverable |
|---|---|---|---|
| 1 | Requirements and capacity math | Run a small local load/latency test on a tiny endpoint to measure req/sec & response time | One 1-page requirements sheet |
| 2 | Databases: SQL vs NoSQL, when to use each | Query both a local SQL (e.g., SQLite) and key-value/NoSQL store; test schema changes & lookups | One decision table with 3 trade-offs |
| 3 | Caching and invalidation | Put a local cache in front of a slow query, measure hit vs miss speed, and test an invalidation bug | One diagram of a cache layer with a failure case |
| 4 | Full design: a URL shortener (small, known problem) | Build a tiny working URL shortener prototype locally to validate your design | One complete ADR using the 5-part template |

ADR template (you fill in every section; I only scaffold it):

```mermaid
flowchart LR
    A[1. Requirements<br/>latency, throughput,<br/>consistency] --> B[2. Capacity<br/>estimates]
    B --> C[3. High-level<br/>diagram]
    C --> D[4. Deep dive and<br/>bottlenecks]
    D --> E[5. Trade-offs and<br/>failure modes]
```

### Phase 2: DevOps and Containers (Weeks 5 to 8)

Goal: you can package, ship, monitor, and debug a small service hands-on.

| Week | Topic | Hands-on lab (practical) | Written deliverable |
|---|---|---|---|
| 5 | Docker basics: image, container, volume | Write a Dockerfile, build an image, run a container with a volume, inspect logs, and shell inside | Annotated Dockerfile + commands note |
| 6 | CI/CD pipeline (build, test, deploy) | Set up a working pipeline (e.g., GitHub Actions) that builds and runs tests on commit | Pipeline file + diagram of each stage |
| 7 | Monitoring: logs, metrics, alerts | Add structured logs & health/metrics to a small app and trigger an alert condition locally | Dashboard plan with 3 alerts and why each exists |
| 8 | Incident drill: something breaks, you find it | Intentionally break a running container/service (bad config, port, or crash) and fix it via logs | A 1-page incident report |

```mermaid
flowchart LR
    Code[Code commit] --> Build[Build image]
    Build --> Test[Run tests]
    Test --> Deploy[Deploy]
    Deploy --> Watch[Monitor]
    Watch -->|alert| Fix[Fix and repeat]
    Fix --> Code
```

### Phase 3: ML Foundations, RAG, and Agents (Weeks 9 to 12)

Goal: you can explain, build, and test a small RAG system and an agent hands-on.

| Week | Topic | Hands-on lab (practical) | Written deliverable |
|---|---|---|---|
| 9 | ML basics: train, test, overfit | Train a tiny ML model in Python, intentionally cause overfitting, and fix it | Diagram of the ML workflow with your results |
| 10 | RAG: chunk, embed, retrieve, answer | Build a small working RAG script on your own `.md` notes and trigger a bad chunking failure | RAG flow diagram + failure case note |
| 11 | Agents: tools, loops, limits | Build a tiny agent script with 1–2 tools and a max-steps stop rule, then run it | Diagram of the agent loop + stop rule |
| 12 | Evaluation: how do you know it works? | Run an automated eval script over 10 test questions against your RAG/agent and log scores | Test plan with 10 questions & pass criteria |

```mermaid
flowchart LR
    Q[User question] --> R[Retrieve chunks]
    R --> P[Build prompt]
    P --> L[LLM answers]
    L --> E[Evaluate against<br/>test questions]
```

### Meaningful Milestone Projects (Built After Beginner Foundations)

Once you build solid beginner knowledge in each phase, we will build **real, portfolio-worthy projects** that directly highlight and apply what you learned:

| After Phase | Suggested Project | Concepts Highlighted in the Project |
|---|---|---|
| Phase 1 | **URL Shortener + Analytics API** | Requirements & capacity math, SQL vs NoSQL trade-offs, cache hit/miss & invalidation, and a complete ADR in `README.md` |
| Phase 2 | **Production-Ready Containerized Service** | Packaging the Phase 1 API with Docker + volumes, automated CI/CD (GitHub Actions), structured logs/metrics, alerts, and an incident runbook |
| Phase 3 | **Personal Tech-Notes RAG & Agent Assistant** | Indexing *your own* `learning-path/` `.md` files, chunking + retrieval, tool-calling agent with a stop rule, automated 10-question eval suite, and Docker/CI |

Each project will live in `projects/` with a clear `README.md` highlighting the exact design decisions, diagrams, and trade-offs you mastered.

### Soft-skills track (separate, 15 minutes per week)

Your original request included soft skills, but the Gemini prompts keep them out of the technical repo. So I propose a separate folder, `soft-skills/`, so the two never mix.

- Weekly: one short technical talk outline (10 minutes).
- Weekly: one standup update rewritten in 3 sentences.
- Monthly: one role-play Q&A with a skeptical reviewer.

---

## Part C: Progress Tracking (so you can see your thinking improve)

Each week you score yourself from 1 to 5 on these:

| Skill | Week 1 score | Week 6 score | Week 12 score |
|---|---|---|---|
| I wrote my attempt before asking for help | | | |
| I explained a trade-off without notes | | | |
| I found a failure case myself | | | |
| I can explain a diagram in plain English | | | |

If the "wrote my attempt first" score stays low, we change the plan, not the rule.

---

## Part D: Repository Layout (Built Step by Step)

Folders and `.md` files are **not** pre-generated upfront. They are created one by one as we learn each topic. Each chapter holds detailed learning notes plus one minimized recap file at the end:

```
learning-path/
  phase-1-system-design/
    01-requirements/                # Created only when we start Chapter 1
      01-what-is-system-design.md   # Detailed notes + diagrams + examples
      02-requirements-and-math.md   # Detailed notes + your attempt + fixes
      labs/                         # Small hands-on scripts/experiments for this chapter
      99-chapter-summary.md         # Minimized recap of the entire chapter
    02-databases/                   # Created next, step by step
      01-sql-vs-nosql.md
      ...
      99-chapter-summary.md
    03-caching/
    04-url-shortener-adr/
  phase-2-devops/
  phase-3-ml-rag-agents/
  projects/                         # Meaningful milestone projects built after each phase
    01-url-shortener-api/           # Created when we reach Project 1
    02-devops-service/              # Created when we reach Project 2
    03-notes-rag-agent/             # Created when we reach Project 3
  soft-skills/
  progress/
    weekly-scores.md
```

**How each chapter folder works:**
1. **Detailed `.md` files (`01-...`, `02-...`):** Written during learning with zero-assumed-knowledge explanations, examples, diagrams, and your own attempts.
2. **Minimized recap (`99-chapter-summary.md`):** Created only at the end of the chapter. Contains all key concepts, mental models, diagrams, and takeaways in compact form for quick future revision.
3. **Daily GitHub sync:** Every session ends with `git add`, `git commit`, and `git push` to keep your GitHub repo updated day-to-day.

---

## Part E: Open Questions for You

1. Which two projects are these, and what tech stacks do they use? The plan should match them.
2. Is 1 hour per day realistic? If not, we will stretch the timeline.
3. Do you want the soft-skills track included, or should it wait until the technical plan is stable?

---

## Part F: Honesty Note

I can make the plan clear and accurate, but I cannot promise 100% correct answers in every case. When I am unsure, I will say so and show you how to verify.
