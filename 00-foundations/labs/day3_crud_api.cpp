// Day 3 Lab: Full CRUD C++ API with path parameters (/notes/:id).

#ifdef _WIN32
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00  // Target Windows 10+ for cpp-httplib
#endif
#endif

#include <iostream>          // Predefined: std::cout
#include <mutex>             // Predefined: std::mutex & std::lock_guard
#include <stdexcept>         // Predefined: std::invalid_argument, std::out_of_range
#include <string>            // Predefined: std::stoi (string to int)
#include <vector>            // Predefined: std::vector
#include "httplib.h"         // Library: httplib::Server
#include "nlohmann/json.hpp" // Library: JSON support

using json = nlohmann::json;

int main() {
    httplib::Server svr;
    std::mutex db_mutex;

    // Each note now has a unique "id" so we can read, update, or delete one note
    std::vector<json> notes_db = {
        {{"id", 1}, {"title", "Day 1: HTTP basics"}, {"done", true}},
        {{"id", 2}, {"title", "Day 2: C++ API and Bruno"}, {"done", true}}
    };
    int next_id = 3; // Auto-increment counter for newly created notes

    // READ ALL: GET /notes
    svr.Get("/notes", [&](const httplib::Request& req, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(db_mutex);
        json reply = {{"count", notes_db.size()}, {"notes", notes_db}};
        res.status = 200;
        res.set_content(reply.dump(2), "application/json");
    });

    // READ ONE: GET /notes/:id  (Example: GET /notes/2)
    svr.Get("/notes/:id", [&](const httplib::Request& req, httplib::Response& res) {
        int target_id = 0;
        try {
            // req.path_params.at("id") grabs the ":id" text from the URL
            target_id = std::stoi(req.path_params.at("id"));
        } catch (const std::exception&) {
            res.status = 400; // Client sent a non-number ID like /notes/abc
            res.set_content(json({{"error", "ID must be a number"}}).dump(2), "application/json");
            return;
        }

        std::lock_guard<std::mutex> lock(db_mutex);
        for (const auto& note : notes_db) {
            if (note["id"] == target_id) {
                res.status = 200;
                res.set_content(note.dump(2), "application/json");
                return;
            }
        }

        res.status = 404; // ID number is valid, but no note has this ID
        res.set_content(json({{"error", "Note not found"}}).dump(2), "application/json");
    });

    // CREATE: POST /notes
    svr.Post("/notes", [&](const httplib::Request& req, httplib::Response& res) {
        try {
            json body = json::parse(req.body);
            if (!body.contains("title") || !body["title"].is_string()) {
                res.status = 400;
                res.set_content(json({{"error", "Missing string field 'title'"}}).dump(2), "application/json");
                return;
            }

            std::lock_guard<std::mutex> lock(db_mutex);
            json new_note = {
                {"id", next_id++},
                {"title", body["title"]},
                {"done", body.value("done", false)}
            };
            notes_db.push_back(new_note);

            res.status = 201;
            res.set_content(json({{"saved", new_note}}).dump(2), "application/json");
        } catch (const json::parse_error&) {
            res.status = 400;
            res.set_content(json({{"error", "Invalid JSON body"}}).dump(2), "application/json");
        }
    });

    // UPDATE: PUT /notes/:id  (Replaces title and done status of an existing note)
    svr.Put("/notes/:id", [&](const httplib::Request& req, httplib::Response& res) {
        int target_id = 0;
        try {
            target_id = std::stoi(req.path_params.at("id"));
        } catch (const std::exception&) {
            res.status = 400;
            res.set_content(json({{"error", "ID must be a number"}}).dump(2), "application/json");
            return;
        }

        try {
            json body = json::parse(req.body);
            if (!body.contains("title") || !body["title"].is_string()) {
                res.status = 400;
                res.set_content(json({{"error", "Missing string field 'title'"}}).dump(2), "application/json");
                return;
            }

            std::lock_guard<std::mutex> lock(db_mutex);
            for (auto& note : notes_db) { // Note: non-const reference so we can edit it
                if (note["id"] == target_id) {
                    note["title"] = body["title"];
                    note["done"] = body.value("done", false);
                    res.status = 200;
                    res.set_content(json({{"updated", note}}).dump(2), "application/json");
                    return;
                }
            }

            res.status = 404;
            res.set_content(json({{"error", "Note not found"}}).dump(2), "application/json");
        } catch (const json::parse_error&) {
            res.status = 400;
            res.set_content(json({{"error", "Invalid JSON body"}}).dump(2), "application/json");
        }
    });

    svr.Delete("/notes/:id", [&](const httplib::Request& req, httplib::Response& res) {
        int target_id = 0;
        try {
            target_id = std::stoi(req.path_params.at("id"));
        } catch (const std::exception&) {
            res.status = 400;
            res.set_content(json({{"error", "ID must be a number"}}).dump(2), "application/json");
            return;
        }

        try {
            std::lock_guard<std::mutex> lock(db_mutex);
            for (size_t i = 0; i < notes_db.size(); i++) { // Note: non-const reference so we can edit it
                if (notes_db[i]["id"] == target_id) {
                    notes_db.erase(notes_db.begin() + i);
                    res.status = 200;
                    res.set_content(json({{"Deleted", target_id}}).dump(2), "application/json");
                    return;
                }
            }

            res.status = 404;
            res.set_content(json({{"error", "Note not found"}}).dump(2), "application/json");
        } catch (const json::parse_error&) {
            res.status = 400;
            res.set_content(json({{"error", "Invalid JSON body"}}).dump(2), "application/json");
        }
    });

    // TODO (Your Turn): Add svr.Delete("/notes/:id", ...) right below!
    // Hint:
    // 1. Parse target_id with std::stoi(req.path_params.at("id")) inside try/catch (400 on error)
    // 2. Lock db_mutex
    // 3. Loop with index i: if (notes_db[i]["id"] == target_id) -> notes_db.erase(notes_db.begin() + i); return 200
    // 4. If loop finishes -> return 404 {"error": "Note not found"}

    std::cout << "Day 3 CRUD Server running on http://localhost:8000 (Ctrl+C to stop)\n";
    svr.listen("127.0.0.1", 8000);
    return 0;
}
