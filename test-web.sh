
#!/bin/bash

echo "================================="
echo "WEB SERVER TESTS"
echo "================================="

# Compile the C program
echo "Compiling C program..."

gcc -Wall -Wextra -std=c11 main.c -o traffic || exit 1

# Check that the webpage exists
echo "Test 1: Checking index.html"

if [ -f index.html ]; then
    echo "PASS: index.html exists"
else
    echo "FAIL: index.html missing"
    exit 1
fi

# Start the Python server in the background
echo "Starting Python server..."

PYTHON=$(command -v python3 || command -v python)

if [ -z "$PYTHON" ]; then
    echo "FAIL: Python is not installed"
    exit 1
fi

"$PYTHON" server.py > server.log 2>&1 &
SERVER_PID=$!

# Stop the server and clean up when the script exits
cleanup() {
    kill "$SERVER_PID" 2>/dev/null
    rm -f server.log web_response.json
}

trap cleanup EXIT

# Wait for the server to become available
SERVER_READY=0

for i in {1..10}; do
    if curl -s http://localhost:8000/ > /dev/null; then
        SERVER_READY=1
        break
    fi
    sleep 1
done

if [ "$SERVER_READY" -ne 1 ]; then
    echo "FAIL: Python server did not start"
    cat server.log
    exit 1
fi

echo "PASS: Python server started"

# Test the simulation endpoint
echo "Test 2: Running web simulation..."

if curl -fsS "http://localhost:8000/simulate?mode=fixed&weather=normal&seed=42" > web_response.json; then
    if grep -q "SIMULATION RESULTS" web_response.json; then
        echo "PASS: Web simulation returned results"
    else
        echo "FAIL: Simulation results missing"
        cat web_response.json
        exit 1
    fi
else
    echo "FAIL: Web simulation request failed"
    cat server.log
    exit 1
fi

echo "================================="
echo "ALL WEB TESTS PASSED"
echo "================================="
