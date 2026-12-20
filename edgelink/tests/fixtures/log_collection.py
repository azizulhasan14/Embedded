"""
Log collection and test artifact management.
"""
import pytest
import subprocess
import os
import time
from datetime import datetime
from pathlib import Path


class LogCollector:
    """Collects logs from various sources during tests."""

    def __init__(self, test_name):
        self.test_name = test_name
        self.start_time = datetime.now()
        self.logs = {}

    def collect_dmesg(self):
        """Collect kernel log messages."""
        try:
            result = subprocess.run(
                ["dmesg", "--since", self.start_time.isoformat()],
                capture_output=True,
                text=True,
                timeout=10
            )
            self.logs["dmesg"] = result.stdout
        except Exception as e:
            self.logs["dmesg_error"] = str(e)

    def collect_journal(self):
        """Collect systemd journal for our services."""
        try:
            result = subprocess.run(
                ["journalctl", "-u", "edgelinkd", "--since", self.start_time.isoformat()],
                capture_output=True,
                text=True,
                timeout=10
            )
            self.logs["journal"] = result.stdout
        except Exception as e:
            self.logs["journal_error"] = str(e)

    def collect_firmware_log(self):
        """Collect firmware UART log if available."""
        # Would read from /dev/ttyACM* or similar
        pass

    def write_artifacts(self, output_dir):
        """Write all collected logs to output directory."""
        output_path = Path(output_dir)
        output_path.mkdir(parents=True, exist_ok=True)

        for name, content in self.logs.items():
            log_file = output_path / f"{self.test_name}_{name}.log"
            with open(log_file, "w") as f:
                f.write(content)


@pytest.fixture
def log_collector(request):
    """Fixture for collecting test logs."""
    test_name = request.node.name
    collector = LogCollector(test_name)

    yield collector

    # Collect logs on teardown
    collector.collect_dmesg()
    collector.collect_journal()

    # Write artifacts
    artifacts_dir = os.environ.get("TEST_ARTIFACTS_DIR", "/tmp/test-artifacts")
    collector.write_artifacts(artifacts_dir)


@pytest.fixture
def capture_dmesg(request):
    """Capture dmesg before and after test."""
    dmesg_before = subprocess.check_output(["dmesg"], text=True).strip()

    yield

    dmesg_after = subprocess.check_output(["dmesg"], text=True).strip()
    if dmesg_after != dmesg_before:
        # New messages appeared - filter relevant ones
        new_messages = dmesg_after.split('\n')[len(dmesg_before.split('\n')):]
        filtered = [m for m in new_messages if 'edgelink' in m.lower()]
        if filtered:
            print("\n".join(filtered))


@pytest.fixture
def monitor_counters():
    """Monitor device counters during test."""
    class CounterSnapshot:
        def __init__(self, device_path="/dev/edgelink0"):
            # Would read from sysfs or device attributes
            pass

    return CounterSnapshot()