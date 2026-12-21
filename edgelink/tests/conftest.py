"""
Pytest configuration for EdgeLink test suite.
Root configuration with custom markers.
"""
import pytest


def pytest_configure(config):
    """Configure custom markers for test selection."""
    config.addinivalue_line(
        "markers", "hil: mark test as hardware-in-the-loop (requires physical hardware)"
    )
    config.addinivalue_line(
        "markers", "integration: mark test as integration test (requires built artifacts)"
    )
    config.addinivalue_line(
        "markers", "fault_injection: mark test as fault injection test"
    )
    config.addinivalue_line(
        "markers", "slow: mark test as slow running"
    )
    config.addinivalue_line(
        "markers", "smoke: mark test as smoke test (quick sanity check)"
    )
    config.addinivalue_line(
        "markers", "soak: mark test as long-duration soak test"
    )
    config.addinivalue_line(
        "markers", "stress: mark test as stress/load test"
    )