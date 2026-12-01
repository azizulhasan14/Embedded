#!/bin/bash
# Run Hardware-in-the-Loop (HIL) tests
# Requires: STM32 Nucleo + Raspberry Pi 4 hardware connected

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(dirname "$SCRIPT_DIR")"
HIL_DIR="$REPO_ROOT/tests/hil"
RESULTS_DIR="$REPO_ROOT/test-results/$(date +%Y%m%d_%H%M%S)"

echo "Running HIL tests..."
echo "Repository: $REPO_ROOT"
echo "Results directory: $RESULTS_DIR"

mkdir -p "$RESULTS_DIR/logs"

# Check for hardware
if ! command -v pytest &> /dev/null; then
    echo "ERROR: pytest not installed (pip install -r requirements.txt)"
    exit 1
fi

# Load test configuration
CONFIG_FILE="$REPO_ROOT/tests/config.yaml"
if [[ ! -f "$CONFIG_FILE" ]]; then
    echo "WARNING: Test config not found at $CONFIG_FILE"
    echo "Using defaults. Create config.yaml from config.yaml.example"
fi

# Run smoke test first
echo ""
echo "=== HIL Smoke Test ==="
cd "$REPO_ROOT"
pytest "$HIL_DIR/test_boot_and_probe.py" \
    -v \
    --tb=short \
    --junitxml="$RESULTS_DIR/junit_smoke.xml" \
    --json-report --json-report-file="$RESULTS_DIR/smoke.json" \
    2>&1 | tee "$RESULTS_DIR/logs/smoke.log"

SMOKE_EXIT=${PIPESTATUS[0]}

if [[ $SMOKE_EXIT -ne 0 ]]; then
    echo ""
    echo "SMOKE TEST FAILED - Hardware may not be ready"
    echo "Check: STM32 flashed, Pi driver loaded, wiring correct"
    exit 1
fi

echo ""
echo "Smoke test passed. Running full HIL suite..."

# Run full HIL test suite
pytest "$HIL_DIR" \
    -v \
    --tb=short \
    --junitxml="$RESULTS_DIR/junit_full.xml" \
    --json-report --json-report-file="$RESULTS_DIR/full.json" \
    2>&1 | tee "$RESULTS_DIR/logs/full.log"

FULL_EXIT=${PIPESTATUS[0]}

echo ""
echo "=== HIL Test Complete ==="
echo "Results: $RESULTS_DIR"
echo "  JUnit XML: $RESULTS_DIR/junit_full.xml"
echo "  JSON: $RESULTS_DIR/full.json"
echo "  Logs: $RESULTS_DIR/logs/"

if [[ $FULL_EXIT -eq 0 ]]; then
    echo "All HIL tests PASSED"
else
    echo "Some HIL tests FAILED"
fi

exit $FULL_EXIT