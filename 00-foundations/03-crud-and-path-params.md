# Chapter 0 — Lesson 3: Full CRUD API (`GET`, `POST`, `PUT`, `DELETE`) & Path IDs

> **Official Sources:**
> - [MDN Web Docs — HTTP Request Methods](https://developer.mozilla.org/en-US/docs/Web/HTTP/Methods)
> - [cpp-httplib — Official GitHub Repo & Docs](https://github.com/yhirose/cpp-httplib)
> - [nlohmann/json — Official Docs](https://json.nlohmann.me/)
> - [cppreference — `std::stoi`](https://en.cppreference.com/w/cpp/string/basic_string/stol)

---

## 1. What is CRUD? (In 1 Minute)

Almost every real app (Notes, Instagram, Amazon, URL Shortener) does just **4 basic actions** called **CRUD**:

| Letter | Action | HTTP Method | Example URL |
|---|---|---|---|
| **C** | **Create** (add new) | `POST` | `POST /notes` |
| **R** | **Read** (view one or all) | `GET` | `GET /notes` or `GET /notes/1` |
| **U** | **Update** (change existing) | `PUT` / `PATCH` | `PUT /notes/1` |
| **D** | **Delete** (remove one) | `DELETE` | `DELETE /notes/1` |

### What is the difference between `PUT` and `PATCH`?
- **`PUT`** replaces the **whole** item (you send both `"title"` and `"done"`).
- **`PATCH`** updates **only one part** (for example, changing only `"done": true`).

### One Easy System-Design Word: **Idempotent**
- **Simple meaning:** Doing the same request **1 time** or **5 times** leaves the server in the **exact same state**.
- **`PUT /notes/1`** is idempotent (setting Note 1 to `"done": true` 5 times still leaves Note 1 as `"done": true`).
- **`POST /notes`** is **NOT** idempotent (sending it 5 times creates 5 separate notes!).

---

## 2. How Path Parameters Work (`/notes/:id`)

Until yesterday, our URLs were fixed (`/notes`, `/notes/done`).
What if you want **only Note #2**? You put `:id` inside the path:

```mermaid
flowchart LR
    Req["Client sends:<br/>GET /notes/2"] --> Match["cpp-httplib matches<br/>pattern /notes/:id"]
    Match --> Param["req.path_params.at('id')<br/>gives string '2'"]
    Param --> Num["std::stoi('2')<br/>turns '2' into int 2"]
    Num --> Reply["Find note with id == 2<br/>Return 200 OK or 404"]
```

> **Remember our Blue vs. Orange Blueprint from Day 2!**
> The 🟦 **Blue skeleton** (`_WIN32_WINNT`, `httplib::Server svr`, `std::mutex`, `svr.listen`) stays **100% the same** in [`day3_crud_api.cpp`](labs/day3_crud_api.cpp). Only the 🟧 **Orange** data (adding `"id"`) and routes change!

---

## 3. Your Turn First (Think Before Running Code!)

Write your short answers here **before** compiling and running today's lab:

1. **Idempotent check:** Why is `DELETE /notes/2` called idempotent even if the 1st click says `200 OK` and the 2nd click says `404 Not Found`? (Think about what is left on the server!)
   - *Your answer:This DELETE /notes/2 called idempotent because if user send the same request one or more time the server remain in same state as state after 1 request, because once the id 2 item get delete then the other request excluding 1 will not do anything*

2. **Bad ID safety:** Suppose a client sends `GET /notes/abc` instead of `GET /notes/2`. What happens if `std::stoi("abc")` runs without `try/catch`? What status code should we return (`200`, `400`, or `404`)?
   - *Your answer: with or without try/catch it will not send anythig, it will send 400 bad request*

3. **Create vs Update:** If you already have Note `#1` and want to change its `"title"`, should you use `POST /notes` or `PUT /notes/1`? Why?
   - *Your answer:PUT /notes/1*

---

## 4. Today's Hands-On Lab (Test CRUD + Write `DELETE` Yourself!)

Today you will:
1. Compile and test `GET /notes/:id` and `PUT /notes/:id` in [`day3_crud_api.cpp`](labs/day3_crud_api.cpp).
2. Write the **`DELETE /notes/:id`** route yourself (there is a `TODO` waiting for you inside [`day3_crud_api.cpp`](labs/day3_crud_api.cpp)!).
3. Save your requests inside a **Bruno Collection** so you can re-test your whole API in 1 click anytime.

### Step 1: Compile & Run `day3_crud_api.cpp`
In PowerShell from `TechSkills`:
```powershell
g++ -std=c++17 -I 00-foundations/labs/include 00-foundations/labs/day3_crud_api.cpp -o 00-foundations/labs/day3_crud_api.exe -lws2_32
.\00-foundations\labs\day3_crud_api.exe
```

### Step 2: Create a Bruno Collection (Keep Your Tests!)
1. Open **Bruno** → Click **Create Collection** → Name it `TechSkills-Notes` (save it anywhere inside `00-foundations/labs/bruno/` or your workspace).
2. Add and run these 4 requests:
   - **`GET http://localhost:8000/notes`** → See `"id": 1` and `"id": 2`.
   - **`GET http://localhost:8000/notes/2`** → Gets only Note #2 (`200 OK`).
   - **`GET http://localhost:8000/notes/99`** → Gets **`404 Not Found`**.
   - **`PUT http://localhost:8000/notes/2`** → Body (JSON): `{"title": "Mastered C++ CRUD", "done": true}` → See **`200 OK`**, then run `GET /notes` to confirm it updated!

### Step 3: Your Coding Challenge — Implement `DELETE /notes/:id`!
Open [`day3_crud_api.cpp`](labs/day3_crud_api.cpp) and find `// TODO (Your Turn): Add svr.Delete("/notes/:id", ...)`:
- Lock `db_mutex`.
- Parse `id` safely with `std::stoi(req.path_params.at("id"))` (copy the small `try/catch` pattern from `GET /notes/:id`).
- Loop over `notes_db` using an index `for (size_t i = 0; i < notes_db.size(); ++i)`.
- If `notes_db[i]["id"] == target_id`, erase it with `notes_db.erase(notes_db.begin() + i);` and return `200 OK` with `{"deleted_id": target_id}`.
- If the loop finishes without finding it, return `404 Not Found`!
- Recompile (`Ctrl + C` the old server first!), start `.exe`, and test `DELETE http://localhost:8000/notes/1` in **Bruno**!

---

## 5. What Did You Notice? (Write 2 Lines Here)

- *What happened when you sent `DELETE /notes/1` the first time vs. the second time?*
  - 
- *What happened when you tested `GET /notes/abc` (non-number ID)?*
  - 

---

Previous: [Lesson 2 — C++ API & Bruno](02-cpp-api-and-bruno.md) · Next: [Lesson 4 — Obsidian & Excalidraw](04-obsidian-and-excalidraw.md)
