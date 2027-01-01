"""
Device control fixtures for HIL testing.
"""
import pytest
import subprocess
import os
import time


class DeviceControl:
    """Helper class for device operations."""

    def __init__(self, config):
        self.config = config
        self.pi_host = config.get("platform", {}).get("pi_host", "localhost")
        self.pi_user = config.get("platform", {}).get("pi_user", "pi")

    def reset_mcu(self):
        """Reset the STM32 MCU via hardware reset line or watchdog."""
        # Placeholder - actual implementation would use GPIO or specific reset method
        pass

    def reboot_pi(self):
        """Reboot the Raspberry Pi."""
        if self.pi_host != "localhost":
            subprocess.run(
                ["ssh", f"{self.pi_user}@{self.pi_host}", "sudo reboot"],
                timeout=30
            )
        else:
            subprocess.run(["sudo", "reboot"])

    def flash_firmware(self, firmware_path):
        """Flash firmware to STM32 via ST-LINK."""
        # Uses openocd or st-flash
        # STM32F446 SWD needs a slow clock and reset attach at 180 MHz overdrive.
        result = subprocess.run(
            ["st-flash", "--connect-under-reset", "--freq=100k",
             "write", firmware_path, "0x08000000"],
            capture_output=True,
            text=True
        )
        return result.returncode == 0

    def load_kernel_module(self, module_path):
        """Load the kernel driver module."""
        result = subprocess.run(
            ["sudo", "insmod", module_path],
            capture_output=True,
            text=True
        )
        return result.returncode == 0

    def unload_kernel_module(self, module_name="edgelink"):
        """Unload the kernel driver module."""
        result = subprocess.run(
            ["sudo", "rmmod", module_name],
            capture_output=True,
            text=True
        )
        return result.returncode == 0

    def restart_daemon(self):
        """Restart the EdgeLink daemon via systemd."""
        subprocess.run(
            ["sudo", "systemctl", "restart", "edgelinkd"],
            timeout=10
        )

    def stop_daemon(self):
        """Stop the EdgeLink daemon."""
        subprocess.run(
            ["sudo", "systemctl", "stop", "edgelinkd"],
            timeout=10
        )


@pytest.fixture(scope="module")
def device_control(config):
    """Device control fixture for HIL tests."""
    return DeviceControl(config)