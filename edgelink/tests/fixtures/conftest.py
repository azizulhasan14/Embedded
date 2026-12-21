"""
Pytest fixtures for EdgeLink HIL test framework.
"""
import pytest
import subprocess
import os
import time


@pytest.fixture(scope="session")
def platform_info():
    """Gather platform information for test reporting."""
    info = {
        "pi_model": "Raspberry Pi 4",
        "kernel_version": subprocess.check_output(["uname", "-r"]).decode().strip(),
        "python_version": subprocess.check_output(["python3", "--version"]).decode().strip(),
    }
    return info


@pytest.fixture(scope="session")
def firmware_version():
    """Get firmware version from the device."""
    # Placeholder - will be implemented when firmware exposes version command
    return {
        "version": "0.1.0-dev",
        "commit": "unknown",
    }


@pytest.fixture
def spi_device():
    """SPI device fixture for protocol tests."""
    return "/dev/spidev0.0"


@pytest.fixture
def edgelink_device():
    """EdgeLink character device fixture."""
    return "/dev/edgelink0"


@pytest.fixture
def timeout_config():
    """Timeout configuration for tests."""
    return {
        "spi_transfer_ms": 100,
        "daemon_start_s": 10,
        "daemon_stop_s": 5,
        "mcu_reset_s": 3,
    }


@pytest.fixture(autouse=True)
def log_collection(request):
    """Automatically collect logs for each test."""
    test_name = request.node.name
    logs = []

    # Hook to collect dmes

    yield logs


@pytest.fixture
def config():
    """Load test configuration."""
    config_path = os.path.join(
        os.path.dirname(os.path.dirname(__file__)),
        "config.yaml"
    )
    if os.path.exists(config_path):
        import yaml
        with open(config_path) as f:
            return yaml.safe_load(f)
    else:
        # Return default config
        return {
            "platform": {
                "pi_host": "localhost",
                "firmware_path": "/tmp/edgelink_firmware.bin",
            },
            "timeouts": {
                "spi_transfer_ms": 100,
            }
        }


def pytest_configure(config):
    """Configure custom markers."""
    config.addinivalue_line(
        "markers", "hil: mark test as hardware-in-the-loop"
    )
    config.addinivalue_line(
        "markers", "integration: mark test as integration test"
    )
    config.addinivalue_line(
        "markers", "slow: mark test as slow running"
    )