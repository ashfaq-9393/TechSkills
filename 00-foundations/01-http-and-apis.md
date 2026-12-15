# Chapter 0 — Lesson 1: How the Web Works (HTTP, APIs, Ports & JSON)

> **Official Sources:**
> - [MDN Web Docs — Overview of HTTP](https://developer.mozilla.org/en-US/docs/Web/HTTP/Overview)
> - [Python Official Docs — `http.server`](https://docs.python.org/3/library/http.server.html)
> - [MDN Web Docs — JSON](https://developer.mozilla.org/en-US/docs/Learn/JavaScript/Objects/JSON)

---

## 1. The Big Picture (In 1 Minute)

Imagine going to a restaurant:
- **You (Client):** You sit at a table and want food. You can be a **web browser** (Chrome/Edge), a **mobile app**, or an **API tool**.
- **Kitchen (Server):** A computer that stays running, makes the answer, and sends it back.
- **Waiter (HTTP & API):** Takes your order to the kitchen, and brings the food back to your table.

```mermaid
sequenceDiagram
    participant C as Client (Your Browser)
    participant S as Server (Python Program)
    C->>S: HTTP Request: "GET /menu"
    Note over S: Server checks what you asked for
    S-->>C: HTTP Response: "200 OK" + JSON data
```

**Important rule (Stateless):**
HTTP has **short memory** (engineers call this **stateless**). Every time you send a request, the server treats it like a fresh, new visit—unless we add cookies or tokens later.

---

## 2. Five Everyday Words You Must Know

| Word | Simple Meaning | Real-Life Example |
|---|---|---|
| **Client** | The app asking for data | Your Chrome browser or phone app |
| **Server** | The program waiting and sending answers | A computer running Python or a database |
| **Port** | A numbered door on a computer | `localhost:8000` means "this PC, door #8000" |
| **API** | A clear menu of requests a server understands | `GET /menu` gives food items; `GET /users` gives users |
| **JSON** | A clean text format computers love to share | `{"name": "Ashfaq", "day": 1}` |

### Why do we need a Port?
Your computer can run many programs at the same time (music, browser, database, Python server).
A **Port** is just a door number (`0` to `65535`) so requests reach the **right** program:
- Door `80` = normal web (`http`)
- Door `443` = locked/safe web (`https`)
- Door `8000` = popular test door for local coding on your PC (`localhost:8000`)

---

## 3. Inside an HTTP Request & Response

Every HTTP talk has **two parts**:

```mermaid
flowchart LR
    subgraph Request["1. Client Sends (Request)"]
        M["Method: GET / POST / DELETE"]
        P["Path: /menu"]
    end
    subgraph Response["2. Server Replies (Response)"]
        SC["Status Code: 200 OK / 404"]
        BD["Body: JSON data"]
    end
    Request --> Response
```

### Common Methods (What action do you want?)
- **`GET`** — "Show me data." (Example: open a page or get a menu)
- **`POST`** — "Save new data." (Example: create a new user or order)
- **`PUT` / `PATCH`** — "Update old data."
- **`DELETE`** — "Remove data."

### Common Status Codes (How did it go?)
| Code | Meaning in Simple Words |
|---|---|
| **`200 OK`** | Everything worked! Here is your data. |
| **`201 Created`** | Saved your new item! |
| **`400 Bad Request`** | *You* sent something wrong or missing. |
| **`404 Not Found`** | That path or page does not exist. |
| **`500 Server Error`** | *The server* crashed or broke inside. |

> **Easy memory trick:** `2xx` = Good · `4xx` = Client mistake · `5xx` = Server mistake.

---

## 4. Your Turn First (Think Before Running Code!)

Write your own short answers right here **before** moving to the next lesson:

1. **In your own words:** What is the difference between a **Client** and a **Server**?
   - *Your answer:Client sends reqest through apps, browser etc to server to get, post, update data in the server, where as Server response to client with the information in json format. main differece is client ask for info and server provide that, if info is not there then reply with relevant response*

2. **Guess the status code:** Suppose you open `http://localhost:8000/pizza`, and the server has NO `/pizza` path. What status code should come back (`200`, `404`, or `500`)?
   - *Your answer: 404*

3. **Guess the method:** If you are building an app where a user clicks **"Add New Note"**, which HTTP method fits best (`GET` or `POST`)?
   - *Your answer:POST*

---

## 5. Today's Hands-On Lab (Run Your First Server!)

We created a tiny 28-line Python server at [`00-foundations/labs/day1_hello_server.py`](labs/day1_hello_server.py).

### Step 1: Start the server
Open PowerShell in `TechSkills` and run:
```powershell
py 00-foundations/labs/day1_hello_server.py
```
Leave that window open! Your server is now listening at **door (port) `8000`**.

### Step 2: Test it like a real user
Open your browser (or a second PowerShell window) and visit these 3 links one by one:
1. `http://localhost:8000/` → Should show a welcome message (**`200 OK`**)
2. `http://localhost:8000/menu` → Should show a JSON menu (**`200 OK`**)
3. `http://localhost:8000/pizza` → Should show an error JSON (**`404 Not Found`**)

### Step 3: Check the server logs
Look back at your first PowerShell window! Every time you refreshed a link, you will see a log line showing:
- The method (`GET`)
- The path (`/menu`)
- The status code (`200` or `404`)

### Step 4: Stop the server
Press **`Ctrl + C`** in the PowerShell window when you are done.

---

## 6. What Did You Notice? (Write 2 Lines Here)

- *What happened when you opened `/pizza`?*
    - pizza' not found.

- *Did the JSON look clean in your browser?*
    - YES
      

Next: [Lesson 2 — C++ API & Bruno](02-cpp-api-and-bruno.md)
