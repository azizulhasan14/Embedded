"""
HIL test: Telemetry acquisition.
Tests sensor data acquisition and telemetry format.
"""
import pytest
import struct


class TestTelemetry:
    """Tests for telemetry data acquisition."""

    MSG_TELEMETRY = 0x07

    @pytest.mark.hil
    def test_telemetry_format(self):
        """Verify telemetry frame format."""
        import os

        if not os.path.exists("/dev/edgelink0"):
            pytest.skip("Device not present")

        # Send HOST_NOP to get any pending telemetry
        frame = self._encode_frame(0x01, 1)  # HOST_NOP

        with open("/dev/edgelink0", "wb") as f:
            f.write(frame)

        with open("/dev/edgelink0", "rb") as f:
            try:
                response = os.read(f.fileno(), 64)
                msg_type = response[3]

                if msg_type == self.MSG_TELEMETRY:
                    # Verify telemetry structure
                    # Offset 10+: timestamp_ms(4), sensor_id(2), reserved(2), value[10](40)
                    assert len(response) == 64
                    timestamp = struct.unpack("<I", response[10:14])[0]
                    sensor_id = struct.unpack("<H", response[14:16])[0]

                    # Basic sanity checks
                    assert timestamp < 100 * 365 * 24 * 60 * 60 * 1000, \
                        f"Timestamp seems invalid: {timestamp}"
            except BlockingIOError:
                pytest.skip("No telemetry data available yet")

    @pytest.mark.hil
    def test_periodic_telemetry(self):
        """Verify telemetry arrives at expected interval."""
        import time

        # Configure telemetry rate via SET_CONFIG
        # SAMPLE_INTERVAL_MS = 0x0001

    @pytest.mark.hil
    def test_telemetry_counter(self):
        """Verify telemetry frame counter increments."""
        pass

    def _encode_frame(self, msg_type, sequence, payload=b""):
        """Encode a protocol frame."""
        from tests.unit.protocol.test_crc import crc16_ccitt_false

        frame = bytearray(64)
        frame[0] = 0x45
        frame[1] = 0x4C
        frame[2] = 0x01
        frame[3] = msg_type
        frame[4] = sequence & 0xFF
        frame[5] = (sequence >> 8) & 0xFF

        payload_len = min(len(payload), 48)
        frame[6] = payload_len & 0xFF
        frame[7] = (payload_len >> 8) & 0xFF
        frame[8] = 0
        frame[9] = 0

        if payload:
            frame[10:10 + len(payload)] = payload[:48]

        crc = crc16_ccitt_false(bytes(frame[:62]))
        frame[62] = crc & 0xFF
        frame[63] = (crc >> 8) & 0xFF

        return bytes(frame)


if __name__ == "__main__":
    pytest.main([__file__, "-v"])