# Chapter 0 — Lesson 2: Building a C++ API & Testing with Bruno

> **Official Sources:**
> - [cppreference — C++ Standard Reference](https://en.cppreference.com/w/Main_Page)
> - [cpp-httplib — Official GitHub Repo & Docs](https://github.com/yhirose/cpp-httplib)
> - [nlohmann/json — Official Docs](https://json.nlohmann.me/)
> - [Bruno — Official Getting Started Docs](https://docs.usebruno.com)

---

## 1. Why C++ Works Differently from Python (In 1 Minute)

On Day 1, Python read our `.py` file and ran it directly.
In **C++**, we do **two steps**:
1. **Compile:** `g++` translates your `.cpp` code into a fast Windows program (`.exe`).
2. **Run:** You start the `.exe` server, and it listens on a port (like `8000`).

```mermaid
flowchart LR
    Code["day2_cpp_api.cpp<br/>(Your C++ code)"] -->|"g++ compiler<br/>+ -lws2_32"| Exe["day2_cpp_api.exe<br/>(Fast program)"]
    Exe -->|"Listen on port 8000"| Bruno["Bruno App<br/>(Sends GET & POST)"]
```

### Why two header files (`httplib.h` and `json.hpp`)?
C++ does not have a built-in HTTP server or JSON tool like Python does.
Instead of installing big, heavy frameworks right now, we use **2 famous single-header libraries**:
- **`httplib.h`** (`cpp-httplib`) — gives us `httplib::Server` in one `.h` file.
- **`json.hpp`** (`nlohmann/json`) — lets us read and write JSON almost like a normal C++ map/vector!

> **Windows note (`-lws2_32`):** When compiling network code on Windows with `g++`, we add `-lws2_32` at the end. That links Windows' built-in networking library (Winsock).

---

## 2. What Your C++ API Will Do Today

We will build a tiny Notes API with **3 routes**:

| Method & Path | What it does | Status Code |
|---|---|---|
| `GET /` | Sends a welcome JSON message | `200 OK` |
| `GET /notes` | Returns a JSON list of all notes | `200 OK` |
| `POST /notes` | Reads your JSON body, saves a new note, or rejects bad JSON | `201 Created` or `400 Bad Request` |

---

## 3. Your Turn First (Think Before Running Code!)

Write your short answers here **before** compiling and running today's lab:

1. **Compiled vs Interpreted:** Why do we ignore `*.exe` in [`.gitignore`](../.gitignore) and only push `.cpp` to GitHub?
   - *Your answer:because this exe file is heavy as well as contian system depemdepcies. so we cannot upload this*

2. **Safe POST input:** Look at `day2_cpp_api.cpp`. What happens if a client sends invalid JSON or forgets the `"title"` field in `POST /notes`? Which status code do we send back (`201`, `400`, or `500`)?
   - *Your answer:404*

3. **Guess the C++ container:** We used `std::vector<json>` in `day2_cpp_api.cpp` to store notes. From your DSA knowledge, why is `vector` a natural fit here?
   - *Your answer:it is best fit here becuase vector is collection of same kind of data and collection of json is also same kind of data that server is responding to client.*

---

## 4. Today's Hands-On Lab (Compile C++ API + Test in Bruno!)

### Step 1: Check `g++` and Bruno are installed
Open PowerShell in `TechSkills` and run:
```powershell
g++ --version
```
*(If `g++` is not installed yet, ask me in chat and I will install **WinLibs `g++`** and **Bruno** for you!)*

### Step 2: Check the two single-header files exist
We place `httplib.h` and `nlohmann/json.hpp` inside:
```text
00-foundations/labs/include/
  httplib.h
  nlohmann/
    json.hpp
```

### Step 3: Compile the C++ server
Run this in PowerShell from `TechSkills`:
```powershell
g++ -std=c++17 -I 00-foundations/labs/include 00-foundations/labs/day2_cpp_api.cpp -o 00-foundations/labs/day2_cpp_api.exe -lws2_32
```

### Step 4: Start the C++ server
```powershell
.\00-foundations\labs\day2_cpp_api.exe
```
Leave this window open! Your C++ server is listening on **`http://localhost:8000`**.

### Step 5: Test `GET` and `POST` visually in **Bruno**
Open the **Bruno** app and try these 4 requests:
1. **`GET http://localhost:8000/notes`** → Click **Send**. See `200 OK` and the JSON list!
2. **`POST http://localhost:8000/notes`** → Body tab → choose **JSON** → paste:
   ```json
   {
     "title": "Learn C++ API",
     "done": true
   }
   ```
   Click **Send**. See **`201 Created`**!
3. Send **`GET http://localhost:8000/notes`** again → See your new note saved in memory!
4. **Break it on purpose:** Send **`POST http://localhost:8000/notes`** with `{ "wrong_key": 123 }`. See **`400 Bad Request`**!

### Step 6: Stop the server
Press **`Ctrl + C`** in the PowerShell window when you are done.

---

## 5. What Did You Notice? (Write 2 Lines Here)

- *What status code and JSON message came back when you sent `{ "wrong_key": 123 }`?*
  - {
  "error": "Missing string field 'title'"
}
- *How did testing in Bruno feel compared to typing URLs in a browser?*
  - very good app thank you for the hands-on on this app

---

## 6. Digging Into the C++ Code (Step-by-Step)

### First: The Server Blueprint (Same Structure vs. What Changes)

In **almost every C++ server you write**, the outer **skeleton** stays the **exact same**. Only your **data** and **routes/logic** change for each app!

- 🟦 **BLUE = Always Same Structure** (copy this skeleton into any new C++ server)
- 🟧 **ORANGE = Varies Per App** (change these for Notes, URL Shortener, Shop, etc.)

```mermaid
flowchart TD
    A["1. Windows 10 flag + #include httplib.h & json.hpp<br/>(ALWAYS SAME)"]:::same --> B["2. int main() + httplib::Server svr;<br/>(ALWAYS SAME)"]:::same
    B --> C["3. Your Data & Lock<br/>e.g. notes_db, users_db, urls_map + std::mutex<br/>(CHANGES PER APP)"]:::varies
    C --> D["4. Your Routes: svr.Get / svr.Post / svr.Delete<br/>path + your logic + res.status + res.set_content<br/>(CHANGES PER APP)"]:::varies
    D --> E["5. svr.listen('127.0.0.1', port); return 0;<br/>(ALWAYS SAME)"]:::same

    classDef same fill:#dbeafe,stroke:#1d4ed8,stroke-width:2px,color:#0f172a;
    classDef varies fill:#ffedd5,stroke:#ea580c,stroke-width:2px,color:#0f172a;
```

#### Quick Comparison Table
| Part | 🟦 Always Same (Skeleton) | 🟧 Changes For Each App |
|---|---|---|
| **Top setup** | `#define _WIN32_WINNT 0x0A00`, `#include "httplib.h"`, `using json = nlohmann::json;` | Extra headers only if needed (like `<unordered_map>` or SQLite) |
| **Server object** | `httplib::Server svr;` | — |
| **Data & storage** | `std::mutex` (to keep data thread-safe) | `notes_db` (Notes app), `urls` map (URL shortener), or a database |
| **Routes** | `svr.Get(...)` / `svr.Post(...)` shape with `(req, res)` | Path names (`/notes`, `/shorten`), checks, and JSON keys returned |
| **Start server** | `svr.listen("127.0.0.1", 8000);` | Only the port number if you want a different door |

#### Reusable C++ Server Skeleton (Save & Reuse Anywhere!)
```cpp
// ==================== [BLUE: ALWAYS SAME SKELETON] ====================
#ifdef _WIN32
#define _WIN32_WINNT 0x0A00
#endif
#include "httplib.h"
#include "nlohmann/json.hpp"
#include <mutex>
using json = nlohmann::json;

int main() {
    httplib::Server svr;
    std::mutex data_mutex;

    // ============ [ORANGE: CHANGES PER APP — YOUR DATA] ===============
    // Example: std::vector<json> items;  OR  std::unordered_map<...> urls;

    // ============ [ORANGE: CHANGES PER APP — YOUR ROUTES] =============
    svr.Get("/your-path", [&](const httplib::Request& req, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(data_mutex);
        json reply = {{"ok", true}};      // Your custom logic & JSON
        res.status = 200;
        res.set_content(reply.dump(2), "application/json");
    });

    // ==================== [BLUE: ALWAYS SAME SKELETON] ====================
    svr.listen("127.0.0.1", 8000);
    return 0;
}
```

---

Now let's understand every C++ piece inside [`day2_cpp_api.cpp`](labs/day2_cpp_api.cpp) and write code yourself!

### Piece 1: `req` and `res` (Input & Output)
Every route receives two boxes from `cpp-httplib`:
```cpp
[](const httplib::Request& req, httplib::Response& res)
```
- **`req` (Request — read-only):** Everything the client sent to you (like `req.body` for JSON text). `const &` means we only read it, we don't change it.
- **`res` (Response — editable):** Empty reply box we fill in:
  ```cpp
  res.status = 200;
  res.set_content(reply.dump(2), "application/json");
  ```

### Piece 2: Why the `[...]` Lambda?
In C++, `[&notes_db, &db_mutex](...) { ... }` is a **lambda** (a quick unnamed function):
- **`[&notes_db, &db_mutex]`** = **Capture list**. It lets the route use `notes_db` and `db_mutex` from `main()` by reference (`&`).
- **`(...)`** = Inputs (`req` and `res`).
- **`{ ... }`** = The code that runs **only when** someone hits that URL.

### Piece 3: Reading & Writing JSON (`nlohmann::json`)
Working with `json` feels like a C++ `map` + `vector`:
```cpp
// 1. Build JSON
json reply = {{"count", notes_db.size()}, {"notes", notes_db}};

// 2. Turn JSON into pretty text (2 spaces indent)
std::string text = reply.dump(2);

// 3. Turn raw text from client into JSON
json body = json::parse(req.body);

// 4. Check fields safely before reading
if (!body.contains("title") || !body["title"].is_string()) { ... }
bool is_done = body.value("done", false); // Uses false if "done" is missing
```

### Piece 4: Staying Safe (`std::mutex` and `try/catch`)
- **`std::mutex` + `std::lock_guard`:** `cpp-httplib` handles multiple users at the same time using threads. Locking `db_mutex` makes sure two users never read/edit `notes_db` at the exact same millisecond (preventing crashes). When the `{ }` block ends, `lock_guard` unlocks automatically.
- **`try / catch (const json::parse_error&)`:** If a client sends broken JSON like `{bad`, `json::parse()` throws an error. `catch` grabs it and sends **`400 Bad Request`** instead of crashing your server!

---

### Your Turn to Write C++ Code! (2 Mini Challenges)

Open [`day2_cpp_api.cpp`](labs/day2_cpp_api.cpp) in VS Code, add these two routes yourself **before** `svr.listen(...)`, then recompile and test in Bruno:

#### Challenge 1 (Easy): Add `GET /notes/count`
Create a route `svr.Get("/notes/count", ...)` that locks `db_mutex` and returns:
```json
{
  "total": 2
}
```
*(Hint: Look at how `GET /notes` uses `notes_db.size()`!)*

#### Challenge 2 (Medium): Add `GET /notes/done`
Create a route `svr.Get("/notes/done", ...)` that loops through `notes_db` and returns **only** the notes where `note["done"] == true`:
```cpp
// Hint: inside the route after locking db_mutex:
std::vector<json> done_notes;
for (const auto& note : notes_db) {
    if (note["done"] == true) {
        done_notes.push_back(note);
    }
}
```

#### Test your new code!
1. Save `day2_cpp_api.cpp` (`Ctrl + S`).
2. Recompile in PowerShell:
   ```powershell
   g++ -std=c++17 -I 00-foundations/labs/include 00-foundations/labs/day2_cpp_api.cpp -o 00-foundations/labs/day2_cpp_api.exe -lws2_32
   ```
3. Run `.\00-foundations\labs\day2_cpp_api.exe` and test **`GET http://localhost:8000/notes/count`** and **`GET http://localhost:8000/notes/done`** in **Bruno**!
4. Add a new note with `POST /notes` (`"done": true`), then check `/notes/count` and `/notes/done` again!

---

Previous: [Lesson 1 — How the Web Works](01-http-and-apis.md) · Next: [Lesson 3 — Full CRUD API](03-crud-and-path-params.md)

