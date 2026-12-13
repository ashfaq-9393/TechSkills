// Day 2 Lab: A tiny C++ REST API using cpp-httplib and nlohmann/json.

#ifdef _WIN32
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00  // Tells MinGW Windows headers to target Windows 10+
#endif
#endif

#include <iostream>          // Predefined: lets us print text with std::cout
#include <mutex>             // Predefined: protects shared data across threads
#include <vector>            // Predefined STL container: dynamic list of notes
#include "httplib.h"         // Library header: gives us httplib::Server
#include "nlohmann/json.hpp" // Library header: lets us build and read JSON

using json = nlohmann::json; // Short nickname for nlohmann::json

int main() {
    httplib::Server svr; // Library class: creates our HTTP server object

    // User-defined in-memory list of JSON notes (resets when server stops)
    std::vector<json> notes_db = {
        {{"title", "Day 1: HTTP basics"}, {"done", true}},
        {{"title", "Day 2: C++ API and Bruno"}, {"done", false}}
    };
    std::mutex db_mutex; // Locks notes_db so two requests cannot edit it at once

    // Predefined method svr.Get(): handles GET requests to "/"
    // [&] lambda = user-defined callback function run on each request
    svr.Get("/", [](const httplib::Request& req, httplib::Response& res) {
        json reply = {
            {"message", "Hello Ashfaq! C++ API is alive."},
            {"port", 8000}
        };
        res.status = 200; // Predefined field: HTTP 200 OK
        // Predefined method: sends JSON string + tells client Content-Type is JSON
        res.set_content(reply.dump(2), "application/json");
    });

    // Handles GET "/notes": returns count and full notes list as JSON
    svr.Get("/notes", [&notes_db, &db_mutex](const httplib::Request& req, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(db_mutex); // Safely lock while reading
        json reply = {
            {"count", notes_db.size()},
            {"notes", notes_db}
        };
        res.status = 200;
        res.set_content(reply.dump(2), "application/json");
    });

    svr.Get("/notes/count", [&notes_db, &db_mutex](const httplib::Request& req, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(db_mutex); // Safely lock while reading
        json reply = {
            {"count", notes_db.size()}
        };
        res.status = 200;
        res.set_content(reply.dump(2), "application/json");
    });

    svr.Get("/notes/done", [&notes_db, &db_mutex](const httplib::Request& req, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(db_mutex); // Safely lock while reading
        std::vector<json> done_notes;
        for(const auto& note: notes_db){
            if(note["done"] == true){
                done_notes.push_back(note);
            }
        }
        json reply = {
            {"notes done", done_notes}
        };
        
        res.status = 200;
        res.set_content(reply.dump(2), "application/json");
    });

    // Predefined method svr.Post(): handles POST "/notes" to save a new note
    svr.Post("/notes", [&notes_db, &db_mutex](const httplib::Request& req, httplib::Response& res) {
        try {
            // json::parse() = library function: turns raw body text into JSON
            json body = json::parse(req.body);

            // Check that "title" exists and is text (string)
            if (!body.contains("title") || !body["title"].is_string()) {
                res.status = 400; // HTTP 400 Bad Request (client mistake)
                res.set_content(json({{"error", "Missing string field 'title'"}}).dump(2), "application/json");
                return;
            }

            json new_note = {
                {"title", body["title"]},
                {"done", body.value("done", false)} // Uses false if "done" is omitted
            };
            {
                std::lock_guard<std::mutex> lock(db_mutex); // Safely lock while adding
                notes_db.push_back(new_note); // Predefined vector method: adds to list
            }

            res.status = 201; // HTTP 201 Created
            res.set_content(json({{"saved", new_note}}).dump(2), "application/json");
        } catch (const json::parse_error&) {
            res.status = 400; // Bad JSON text from client
            res.set_content(json({{"error", "Invalid JSON body"}}).dump(2), "application/json");
        }
    });

    std::cout << "C++ Server running on http://localhost:8000 (Ctrl+C to stop)\n";
    svr.listen("127.0.0.1", 8000); // Predefined method: starts listening on port 8000
    return 0;
}
