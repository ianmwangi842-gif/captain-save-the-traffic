
from http.server import HTTPServer, SimpleHTTPRequestHandler
import subprocess
import json
from urllib.parse import urlparse, parse_qs

class TrafficHandler(SimpleHTTPRequestHandler):

    def do_GET(self):
        if self.path.startswith("/simulate"):
            query = parse_qs(urlparse(self.path).query)

            mode = query.get("mode", ["fixed"])[0]
            weather = query.get("weather", ["normal"])[0]
            seed = query.get("seed", ["42"])[0]

            if mode not in ["fixed", "adaptive"]:
                self.send_error(400, "Invalid mode")
                return

            if weather not in ["normal", "rain", "heavy_rain"]:
                self.send_error(400, "Invalid weather")
                return

            if not seed.isdigit():
                self.send_error(400, "Invalid seed")
                return

            try:
                result = subprocess.run(
                    ["./traffic", mode, weather, seed],
                    capture_output=True,
                    text=True,
                    timeout=10
                )

                response = {
                    "success": result.returncode == 0,
                    "output": result.stdout,
                    "error": result.stderr
                }

                self.send_response(200 if result.returncode == 0 else 500)
                self.send_header("Content-Type", "application/json")
                self.send_header("Access-Control-Allow-Origin", "*")
                self.end_headers()
                self.wfile.write(json.dumps(response).encode())

            except subprocess.TimeoutExpired:
                self.send_error(504, "Simulation timed out")

        else:
            super().do_GET()


server = HTTPServer(("0.0.0.0", 8000), TrafficHandler)

print("Captain Save the Traffic server running on port 8000")

server.serve_forever()
