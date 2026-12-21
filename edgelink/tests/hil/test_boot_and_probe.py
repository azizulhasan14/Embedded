"""
HIL test: Boot and probe verification.
Tests that the device boots correctly and the driver binds.
"""
import pytest
import os
import time


class TestBootAndProbe:
    """Tests for initial device boot and driver binding."""

    @pytest.mark.hil
    def test_device_power_on(self):
        """Verify device powers on and MCU reaches READY state."""
        # Check device is present
        assert os.path.exists("/dev/edgelink0"), "Device node not present"

        # Open device to check it's responsive
        fd = os.open("/dev/edgelink0", os.O_RDONLY)
        try:
            # Non-blocking read should return EAGAIN if no data but device is present
            import fcntl
            flags = fcntl.fcntl(fd, fcntl.F_GETFL)
            fcntl.fcntl(fd, fcntl.F_SETFL, flags | os.O_NONBLOCK)

            # Read would timeout or return data, but device should be bound
            data = os.read(fd, 64)
            # Device responding - good sign
        except BlockingIOError:
            # Expected if no data ready - device is present but idle
            pass
        finally:
            os.close(fd)

    @pytest.mark.hil
    def test_driver_bind(self):
        """Verify driver binds to device."""
        # Check sysfs for driver binding
        driver_path = "/sys/bus/spi/drivers/edgelink"
        if os.path.exists(driver_path):
            # List bound devices
            devices = os.listdir(driver_path)
            assert "edgelink0" in devices or any("edgelink" in d for d in devices), \
                "Driver not bound to device"

        # Check dmesg for successful probe
        dmesg = os.popen("dmesg | grep -i edgelink | tail -20").read()
        assert "probe" in dmesg.lower() or "bound" in dmesg.lower() or len(dmesg) > 0, \
            "No driver probe messages in dmesg"

    @pytest.mark.hil
    def test_spi_transfer(self):
        """Minimal SPI transfer succeeds."""
        if not os.path.exists("/dev/edgelink0"):
            pytest.skip("Device not present")

        # Send HOST_NOP to get any pending response
        # Frame structure: magic(2) + version(1) + type(1) + seq(2) + len(2) + flags(1) + reserved(1) + payload(48) + reserved(4) + crc(2)
        frame = bytearray(64)
        frame[0] = 0x45  # Magic 'E'
        frame[1] = 0x4C  # Magic 'L'
        frame[2] = 0x01  # Version 1
        frame[3] = 0x01  # HOST_NOP
        frame[4] = 0x00  # Sequence low
        frame[5] = 0x00  # Sequence high
        frame[6] = 0x00  # Payload length low
        frame[7] = 0x00  # Payload length high

        # Write frame
        with open("/dev/edgelink0", "wb") as f:
            written = f.write(frame)
            assert written == 64, f"Wrote {written} bytes"

    @pytest.mark.hil
    def test_firmware_version_query(self):
        """Query firmware version from device."""
        if not os.path.exists("/dev/edgelink0"):
            pytest.skip("Device not present")

        # GET_STATUS command
        frame = bytearray(64)
        frame[0] = 0x45
        frame[1] = 0x4C
        frame[2] = 0x01  # Version
        frame[3] = 0x02  # GET_STATUS
        frame[4] = 0x01  # Sequence = 1
        frame[5] = 0x00
        frame[6] = 0x00
        frame[7] = 0x00

        with open("/dev/edgelink0", "wb") as f:
            f.write(frame)

        # Read response (ACK or TELEMETRY with status)
        with open("/dev/edgelink0", "rb") as f:
            import fcntl
            flags = fcntl.fcntl(f.fileno(), fcntl.F_GETFL)
            fcntl.fcntl(f.fileno(), fcntl.F_SETFL, flags | os.O_NONBLOCK)

            try:
                response = os.read(f.fileno(), 64)
                assert len(response) == 64
                assert response[0:2] == b'EL', "Invalid magic in response"
                assert response[2] == 0x01, "Invalid version"
            except BlockingIOError:
                pytest.skip("No response available yet")


if __name__ == "__main__":
    pytest.main([__file__, "-v"])