"""
Fault injection: Corrupted frame handling.
Tests that the system properly handles malformed frames.
"""
import pytest
import struct


class TestCorruptedFrames:
    """Tests for corrupted frame fault injection."""

    @pytest.mark.fault_injection
    def test_corrupted_crc(self):
        """Send frame with corrupted CRC."""
        import os

        if not os.path.exists("/dev/edgelink0"):
            pytest.skip("Device not present")

        # Create valid frame then corrupt CRC
        frame = self._encode_frame(0x02, 1)  # GET_STATUS
        frame = bytearray(frame)
        frame[62:64] = [0x00, 0x00]  # Zero CRC (always wrong)

        with open("/dev/edgelink0", "wb") as f:
            f.write(frame)

        # Device should:
        # 1. Reject the frame
        # 2. Increment CRC error counter
        # 3. Not crash

    @pytest.mark.fault_injection
    def test_wrong_magic(self):
        """Send frame with wrong magic bytes."""
        import os

        if not os.path.exists("/dev/edgelink0"):
            pytest.skip("Device not present")

        frame = bytearray(64)
        frame[0] = 0x00
        frame[1] = 0x00  # Wrong magic
        frame[2] = 0x01
        frame[3] = 0x02  # GET_STATUS
        frame[4] = 1
        frame[5] = 0

        # Calculate CRC for wrong-magic frame
        from tests.unit.protocol.test_frame_encoding import crc16_ccitt_false
        crc = crc16_ccitt_false(bytes(frame[:62]))
        frame[62] = crc & 0xFF
        frame[63] = (crc >> 8) & 0xFF

        with open("/dev/edgelink0", "wb") as f:
            f.write(frame)

    @pytest.mark.fault_injection
    def test_invalid_version(self):
        """Send frame with unsupported version."""
        import os

        if not os.path.exists("/dev/edgelink0"):
            pytest.skip("Device not present")

        frame = self._encode_frame(0x02, 2)  # GET_STATUS
        frame = bytearray(frame)
        frame[2] = 0x99  # Invalid version

        # Recalculate CRC
        from tests.unit.protocol.test_frame_encoding import crc16_ccitt_false
        crc = crc16_ccitt_false(bytes(frame[:62]))
        frame[62] = crc & 0xFF
        frame[63] = (crc >> 8) & 0xFF

        with open("/dev/edgelink0", "wb") as f:
            f.write(frame)

    @pytest.mark.fault_injection
    def test_unknown_message_type(self):
        """Send frame with unknown message type."""
        import os

        if not os.path.exists("/dev/edgelink0"):
            pytest.skip("Device not present")

        frame = self._encode_frame(0xFF, 3)  # Unknown type

        with open("/dev/edgelink0", "wb") as f:
            f.write(frame)

    @pytest.mark.fault_injection
    def test_oversized_payload(self):
        """Send frame claiming payload > 48 bytes."""
        import os

        if not os.path.exists("/dev/edgelink0"):
            pytest.skip("Device not present")

        frame = bytearray(64)
        frame[0] = 0x45
        frame[1] = 0x4C
        frame[2] = 0x01
        frame[3] = 0x03  # SET_CONFIG
        frame[4] = 1
        frame[5] = 0
        frame[6] = 0x30  # 48 in low byte
        frame[7] = 0x00  # 0 in high byte -> claims 48+ bytes? (Invalid)

        with open("/dev/edgelink0", "wb") as f:
            f.write(frame)

    @pytest.mark.fault_injection
    def test_reserved_bits_set(self):
        """Send frame with reserved bits set to non-zero."""
        import os

        if not os.path.exists("/dev/edgelink0"):
            pytest.skip("Device not present")

        frame = self._encode_frame(0x02, 4)  # GET_STATUS
        frame = bytearray(frame)
        frame[8] = 0xFF  # All flags set (should be 0 in V1)
        frame[9] = 0x55  # Non-zero reserved

        # Recalculate CRC
        from tests.unit.protocol.test_frame_encoding import crc16_ccitt_false
        crc = crc16_ccitt_false(bytes(frame[:62]))
        frame[62] = crc & 0xFF
        frame[63] = (crc >> 8) & 0xFF

        with open("/dev/edgelink0", "wb") as f:
            f.write(frame)

    def _encode_frame(self, msg_type, sequence, payload=b""):
        """Encode a protocol frame."""
        from tests.unit.protocol.test_frame_encoding import crc16_ccitt_false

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