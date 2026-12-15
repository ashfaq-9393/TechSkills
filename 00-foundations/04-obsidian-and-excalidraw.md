# Chapter 0 — Lesson 4: Visual Notes & Diagrams (Obsidian + Excalidraw)

> **Official Sources:**
> - [Obsidian Official Help — Graph View & Vaults](https://help.obsidian.md/Plugins/Graph+view)
> - [Excalidraw — Whiteboard App](https://excalidraw.com) · [Excalidraw Docs](https://docs.excalidraw.com)

---

## 1. Why Today Matters (Never Forget What You Learned)

Reading plain text feels easy today, and gets forgotten in 3 days.
To remember fast, your brain needs **2 things**:
1. **Connections** (**Obsidian**): Links your `.md` notes together into a visual web (**Graph View**) so you see how everything connects.
2. **Pictures** (**Excalidraw**): Drawing boxes and arrows yourself fixes the idea in your memory far better than reading.

```mermaid
flowchart LR
    Notes["Your .md Notes<br/>(Day 1, Day 2, Day 3)"] --> Obsidian["Obsidian App<br/>(Opens TechSkills/ folder)"]
    Obsidian --> Graph["Graph View<br/>(Shows connected dots)"]
    Excal["Excalidraw<br/>(Hand-drawn diagrams)"] --> Notes
```

> **Great news:** Obsidian reads your normal `.md` files directly from `TechSkills/`. It does **not** lock your files into a secret format—everything stays plain Markdown for GitHub!

---

## 2. Two Super-Useful Tips

### Tip A: Use Standard Markdown Links (`[Text](file.md)`)
Obsidian supports both `[[Wiki Links]]` and standard Markdown links `[Lesson 1](01-http-and-apis.md)`.
- **Use standard `[Text](file.md)` links!**
- Why? They work **both** in **Obsidian Graph View** AND on **GitHub**!

### Tip B: Fast Excalidraw Keyboard Shortcuts
At [excalidraw.com](https://excalidraw.com) (no sign-up needed):
- Press **`R`** → Draw a **Rectangle** (boxes like Client, Server, DB)
- Press **`A`** → Draw an **Arrow** (`GET /notes`, `200 OK`)
- Press **`T`** → Add **Text**
- Press **`?`** → See all shortcuts

---

## 3. Your Turn First (Think Before Opening the Apps!)

Write your short answers here **before** running today's hands-on steps:

1. **Orphan Notes:** In Obsidian's Graph View, what does an unlinked dot floating alone on the outside tell you?
   - *Your answer:how .md files links with each other*

2. **Standard Links vs Wiki Links:** Why do we prefer `[Lesson 2](02-cpp-api-and-bruno.md)` instead of `[[02-cpp-api-and-bruno]]` in our GitHub repo?
   - *Your answer:because it suppot markdown file*

3. **Memory check (without looking back!):** Draw or list in 4 arrows what happens from when **Bruno** clicks Send on `POST /notes` until **your C++ server** replies `201 Created`:
   - *Your answer:1.post carries json body what to post.
                  2.In server search for /notes to post
                  3.handle bad request and send 4xx
                  4.If request is valid save in the database and reply with 2xx*

---

## 4. Today's Hands-On Lab (Interactive Visual Apps!)

### Step 1: Open `TechSkills/` inside Obsidian
1. Open the **Obsidian** app (if not installed yet, ask me in chat to install `Obsidian.Obsidian` via `winget`!).
2. Click **"Open folder as vault"** → choose `c:\Users\mdash\OneDrive\Desktop\TechSkills`.
3. Press **`Ctrl + P`** → type `Graph view: Open graph view` → press **Enter**.
4. Look at your notes! Notice how they are separate dots right now.

### Step 2: Connect Your Notes Together
Open `01-http-and-apis.md`, `02-cpp-api-and-bruno.md`, and `03-crud-and-path-params.md` in VS Code or Obsidian, and add a small **"Next / Previous"** link at the bottom of each one (for example: `Next: [Lesson 2 — C++ API & Bruno](02-cpp-api-and-bruno.md)`).
Look back at **Obsidian Graph View**—watch the dots snap together with lines!

### Step 3: Draw Your First Architecture Diagram in Excalidraw
1. Open **[excalidraw.com](https://excalidraw.com)** in your browser.
2. Using **`R`** (boxes), **`A`** (arrows), and **`T`** (text), draw the full flow of your **Day 3 C++ CRUD Server**:
   - **Bruno Client** → sends `GET / PUT / POST / DELETE` to **`localhost:8000`**
   - **`httplib::Server`** → locks **`std::mutex`** → reads/updates **`notes_db`**
   - Replies **`200` / `201` / `400` / `404`** JSON back to Bruno!
3. Export your drawing as PNG (**Menu → Export image → Save to disk**) into:
   `00-foundations/diagrams/day3-crud-flow.png`
4. Preview your saved diagram right inside this file or Obsidian!

---

## 5. What Did You Notice? (Write 2 Lines Here)

- *How did your C++ CRUD flow look when you drew it yourself in Excalidraw?*
  - it looks very good.
- *What changed in Obsidian's Graph View after you linked Lessons 1, 2, and 3?*
  - they are linked one after other, good work

### Your Saved Excalidraw Diagram
![Day 3 C++ CRUD Flow](diagrams/day3-crud-flow.png)

---

Previous: [Lesson 3 — Full CRUD API](03-crud-and-path-params.md)
