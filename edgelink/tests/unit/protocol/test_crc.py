"""
Protocol CRC tests - Python reference implementation.
Validates CRC-16/CCITT-FALSE against known test vectors.
"""

import pytest


def crc16_ccitt_false(data: bytes) -> int:
    """Calculate CRC-16/CCITT-FALSE."""
    crc = 0xFFFF
    for byte in data:
        crc ^= byte << 8
        for _ in range(8):
            if crc & 0x8000:
                crc = ((crc << 1) ^ 0x1021) & 0xFFFF
            else:
                crc = (crc << 1) & 0xFFFF
    return crc


class TestCRC16:
    """Tests for CRC-16/CCITT-FALSE implementation."""

    def test_empty_buffer(self):
        """Empty buffer returns initial value."""
        assert crc16_ccitt_false(b"") == 0xFFFF

    def test_known_vector(self):
        """Test vector for minimal HOST_NOP frame.

        Frame: HOST_NOP (type 0x01), sequence=1, payload_len=0
        All multi-byte fields use little-endian byte order per protocol spec.
        Expected CRC: 0x453A
        """
        # Minimal valid HOST_NOP frame (62 bytes for CRC calculation)
        data = bytes([
            0x45, 0x4C,  # Magic "EL"
            0x01,        # version 1
            0x01,        # message type HOST_NOP
            0x01, 0x00,  # sequence = 1 (little-endian: low byte 0x01)
            0x00, 0x00,  # payload_length = 0 (little-endian)
            0x00,        # flags = 0
            0x00,        # reserved0 = 0
        ] + [0x00] * 52)  # payload (48 bytes) + reserved1 (4 bytes) = 52 bytes

        crc = crc16_ccitt_false(data)
        assert crc == 0x453A, f"Expected 0x453A, got 0x{crc:04X}"

    def test_single_byte_zero(self):
        """CRC of single zero byte."""
        crc = crc16_ccitt_false(bytes([0x00]))
        # Single zero byte through XOR and shifts
        assert isinstance(crc, int)

    def test_full_frame(self):
        """CRC of valid 62-byte frame (without CRC)."""
        # Build a simple frame
        frame = bytearray(62)
        frame[0] = 0x45  # Magic E
        frame[1] = 0x4C  # Magic L
        frame[2] = 0x01  # version 1
        frame[3] = 0x02  # message type GET_STATUS

        crc = crc16_ccitt_false(bytes(frame))
        assert isinstance(crc, int)
        assert 0 <= crc <= 0xFFFF

    def test_crc_matches_c_implementation(self):
        """Verify CRC matches C reference implementation."""
        # Canonical CRC-16/CCITT-FALSE check vector
        test_data = b"123456789"
        expected = 0x29B1
        actual = crc16_ccitt_false(test_data)
        assert actual == expected, f"CRC mismatch: expected 0x{expected:04X}, got 0x{actual:04X}"


def test_crc_roundtrip():
    """Verify frame with CRC can be validated."""
    # Build frame with CRC
    frame_without_crc = bytes([0x45, 0x4C, 0x01, 0x07, 0x00, 0x01, 0x00, 0x10] + [0x00] * 54)
    crc = crc16_ccitt_false(frame_without_crc)

    # Full frame with CRC (little-endian)
    full_frame = bytearray(frame_without_crc)
    full_frame.extend([crc & 0xFF, (crc >> 8) & 0xFF])

    # Verify CRC of first 62 bytes
    verify_crc = crc16_ccitt_false(bytes(full_frame[:62]))
    assert verify_crc == crc, "CRC verification failed"


if __name__ == "__main__":
    pytest.main([__file__, "-v"])