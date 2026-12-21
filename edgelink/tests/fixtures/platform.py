"""
Platform discovery and hardware identification fixtures.
"""
import pytest
import subprocess
import os
import re


@pytest.fixture(scope="session")
def platform():
    """Discover platform capabilities and connected hardware."""
    info = {
        "pi_model": None,
        "kernel_version": None,
        "spi_available": False,
        "device_present": False,
        "firmware_version": None,
    }

    # Detect Raspberry Pi model
    try:
        with open("/proc/device-tree/model", "r") as f:
            info["pi_model"] = f.read().strip()
    except FileNotFoundError:
        info["pi_model"] = "Unknown (may not be Raspberry Pi)"

    # Get kernel version
    info["kernel_version"] = subprocess.check_output(
        ["uname", "-r"], text=True
    ).strip()

    # Check SPI availability
    info["spi_available"] = os.path.exists("/dev/spidev0.0")

    # Check for EdgeLink device
    info["device_present"] = os.path.exists("/dev/edgelink0")

    return info


@pytest.fixture(scope="session")
def spi_device_config(platform):
    """Get SPI device configuration for the platform."""
    if not platform["spi_available"]:
        pytest.skip("SPI not available on this platform")

    return {
        "device": "/dev/spidev0.0",
        "speed_max": 10000000,  # 10 MHz
        "mode": 0,  # CPOL=0, CPHA=0
    }


@pytest.fixture
def firmware_info():
    """Get firmware information from device."""
    return {
        "version": "0.1.0-dev",
        "commit": "unknown",
        "build_date": "unknown",
    }