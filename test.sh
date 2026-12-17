
#!/bin/bash

echo "================================="
echo "CAPTAIN SAVE THE TRAFFIC TESTS"
echo "================================="

# Test 1: Fixed mode
echo "Test 1: Fixed mode"
./traffic fixed normal 42 > test_output.txt

if grep -q "Simulation completed successfully" test_output.txt; then
    echo "PASS: Fixed mode"
else
    echo "FAIL: Fixed mode"
    exit 1
fi

# Test 2: Adaptive mode
echo "Test 2: Adaptive mode"
./traffic adaptive rain 42 > test_output.txt

if grep -q "Simulation completed successfully" test_output.txt; then
    echo "PASS: Adaptive mode"
else
    echo "FAIL: Adaptive mode"
    exit 1
fi

# Test 3: Heavy rain
echo "Test 3: Heavy rain"
./traffic fixed heavy_rain 42 > test_output.txt

if grep -q "Simulation completed successfully" test_output.txt; then
    echo "PASS: Heavy rain"
else
    echo "FAIL: Heavy rain"
    exit 1
fi

# Test 4: Invalid mode
echo "Test 4: Invalid mode"

if ./traffic invalid rain 42 > test_output.txt 2>&1; then
    echo "FAIL: Invalid mode was accepted"
    exit 1
else
    echo "PASS: Invalid mode rejected"
fi

# Test 5: Invalid weather
echo "Test 5: Invalid weather"

if ./traffic fixed snow 42 > test_output.txt 2>&1; then
    echo "FAIL: Invalid weather was accepted"
    exit 1
else
    echo "PASS: Invalid weather rejected"
fi

rm -f test_output.txt

echo "================================="
echo "ALL TESTS PASSED"
echo "================================="
