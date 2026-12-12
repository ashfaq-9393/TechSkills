"""Day 1 Lab: A tiny local HTTP server using Python's built-in tools."""

import json  # Built-in module: converts Python dicts to JSON text
from http.server import BaseHTTPRequestHandler, HTTPServer  # Built-in web server classes

PORT = 8000  # Door number where our server listens


# User-defined class that inherits built-in BaseHTTPRequestHandler
class SimpleHandler(BaseHTTPRequestHandler):
    # User-defined helper method: packs a dict as JSON and sends the reply
    def send_json(self, status_code: int, data: dict) -> None:
        # json.dumps() = predefined: dict -> pretty JSON text; .encode() = text -> bytes
        body = json.dumps(data, indent=2).encode("utf-8")

        # Predefined method: writes the status line (e.g., 200 OK or 404 Not Found)
        self.send_response(status_code)

        # Predefined method: adds a header (metadata telling browser "this body is JSON")
        self.send_header("Content-Type", "application/json")

        # Predefined method: marks the end of headers before the body starts
        self.end_headers()

        # Predefined stream (wfile): sends the actual JSON bytes back to the client
        self.wfile.write(body)

    # Predefined hook method (BaseHTTPRequestHandler calls this automatically on GET)
    def do_GET(self) -> None:
        if self.path == "/":  # self.path = built-in string holding the requested URL path
            self.send_json(200, {"message": "Hello Ashfaq! Your server is alive.", "port": PORT})
        elif self.path == "/menu":
            self.send_json(200, {"items": ["chai", "samosa", "coffee"]},{"rates": ["10", "20", "20"]})
        else:
            self.send_json(404, {"error": f"Path '{self.path}' not found."})


if __name__ == "__main__":  # Runs only when you execute this file directly
    # Predefined class: binds our handler to localhost:8000
    server = HTTPServer(("localhost", PORT), SimpleHandler)
    print(f"Server running on http://localhost:{PORT} (Press Ctrl+C to stop)")

    # Predefined method: keeps the server waiting in a loop until Ctrl+C
    server.serve_forever()
