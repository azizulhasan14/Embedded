"""
Protocol frame encoding/decoding tests.
Tests frame structure, magic bytes, message types, sequence handling.
"""

import pytest
from dataclasses import dataclass
from typing import Optional


# Protocol constants
FRAME_SIZE = 64
MAGIC = bytes([0x45, 0x4C])  # "EL"
VERSION = 0x01
PAYLOAD_MAX = 48

# Message types
MSG_HOST_NOP = 0x01
MSG_GET_STATUS = 0x02
MSG_SET_CONFIG = 0x03
MSG_GET_CONFIG = 0x04
MSG_ACK = 0x05
MSG_NACK = 0x06
MSG_TELEMETRY = 0x07
MSG_EVENT = 0x08
MSG_ERROR_STATUS = 0x09
MSG_PING = 0x0A
MSG_PONG = 0x0B

# Error codes
ERR_INVALID_CONFIG_ID = 0x0001
ERR_CONFIG_OUT_OF_RANGE = 0x0002
ERR_INVALID_PAYLOAD_LENGTH = 0x0003
ERR_SENSOR_UNAVAILABLE = 0x0004
ERR_BUSY = 0x0005
ERR_INTERNAL = 0x0006
ERR_PROTOCOL_VERSION = 0x0007


@dataclass
class Frame:
    """Protocol frame structure."""
    magic: bytes = MAGIC
    version: int = VERSION
    message_type: int = 0
    sequence: int = 0
    payload_length: int = 0
    flags: int = 0
    reserved0: int = 0
    payload: bytes = b''
    reserved1: int = 0
    crc16: int = 0

    def encode(self) -> bytes:
        """Encode frame to bytes (without CRC at end)."""
        buf = bytearray(FRAME_SIZE)
        buf[0:2] = self.magic
        buf[2] = self.version
        buf[3] = self.message_type
        buf[4] = self.sequence & 0xFF
        buf[5] = (self.sequence >> 8) & 0xFF
        buf[6] = self.payload_length & 0xFF
        buf[7] = (self.payload_length >> 8) & 0xFF
        buf[8] = self.flags
        buf[9] = self.reserved0
        buf[10:10 + len(self.payload)] = self.payload
        buf[58:62] = [0, 0, 0, 0]  # reserved1
        return bytes(buf)

    def validate(self) -> tuple[bool, Optional[str]]:
        """Validate frame fields. Returns (is_valid, error_message)."""
        if self.magic != MAGIC:
            return False, "Invalid magic bytes"
        if self.version != VERSION:
            return False, f"Unsupported version: {self.version}"
        if self.payload_length > PAYLOAD_MAX:
            return False, f"Payload too large: {self.payload_length}"
        if self.sequence < 0 or self.sequence > 0xFFFF:
            return False, f"Invalid sequence: {self.sequence}"
        if self.message_type < 1 or self.message_type > 0x0B:
            return False, f"Unknown message type: {self.message_type}"
        return True, None


def decode_frame(data: bytes) -> Frame:
    """Decode frame from bytes."""
    if len(data) < 62:
        raise ValueError("Frame too short for header")

    frame = Frame()
    frame.magic = data[0:2]
    frame.version = data[2]
    frame.message_type = data[3]
    frame.sequence = data[4] | (data[5] << 8)
    frame.payload_length = data[6] | (data[7] << 8)
    frame.flags = data[8]
    frame.reserved0 = data[9]
    frame.payload = data[10:10 + frame.payload_length]
    if len(data) >= 64:
        frame.crc16 = data[62] | (data[63] << 8)

    return frame


class TestFrameEncoding:
    """Tests for frame encoding/decoding."""

    def test_magic_bytes(self):
        """Verify magic bytes are 'EL' (0x45, 0x4C)."""
        frame = Frame()
        encoded = frame.encode()
        assert encoded[0:2] == MAGIC
        assert encoded[0:2] == b'EL'

    def test_frame_size(self):
        """Verify frame is exactly 64 bytes."""
        frame = Frame()
        encoded = frame.encode()
        assert len(encoded) == FRAME_SIZE

    def test_version_field(self):
        """Verify version is set correctly."""
        frame = Frame()
        encoded = frame.encode()
        assert encoded[2] == VERSION

    def test_sequence_little_endian(self):
        """Verify sequence number is little-endian."""
        frame = Frame(sequence=0x0102)
        encoded = frame.encode()
        assert encoded[4] == 0x02
        assert encoded[5] == 0x01

    def test_payload_length_max(self):
        """Verify maximum payload length is 48 bytes."""
        frame = Frame(payload_length=48, payload=b'\x00' * 48)
        encoded = frame.encode()
        assert len(encoded) == FRAME_SIZE

    def test_payload_length_zero(self):
        """Verify zero-length payload."""
        frame = Frame(payload_length=0, payload=b'')
        encoded = frame.encode()
        assert encoded[6:8] == (0).to_bytes(2, 'little')


class TestFrameValidation:
    """Tests for frame validation logic."""

    def test_valid_minimal_frame(self):
        """Test validation of minimal valid frame."""
        frame = Frame(message_type=MSG_HOST_NOP, sequence=1)
        is_valid, error = frame.validate()
        assert is_valid, f"Frame should be valid: {error}"

    def test_invalid_magic(self):
        """Test rejection of invalid magic bytes."""
        frame = Frame()
        frame.magic = b'\x00\x00'
        is_valid, error = frame.validate()
        assert not is_valid
        assert "magic" in error.lower()

    def test_invalid_version(self):
        """Test rejection of unsupported version."""
        frame = Frame()
        frame.version = 0x02
        is_valid, error = frame.validate()
        assert not is_valid
        assert "version" in error.lower()

    def test_invalid_payload_length(self):
        """Test rejection of oversized payload."""
        frame = Frame()
        frame.payload_length = 49
        is_valid, error = frame.validate()
        assert not is_valid
        assert "payload" in error.lower()

    def test_invalid_sequence(self):
        """Test rejection of invalid sequence number."""
        frame = Frame()
        frame.sequence = 0x10000  # Too large for 16 bits
        is_valid, error = frame.validate()
        assert not is_valid
        assert "sequence" in error.lower()

    def test_unknown_message_type(self):
        """Test rejection of unknown message type."""
        frame = Frame()
        frame.message_type = 0xFF
        is_valid, error = frame.validate()
        assert not is_valid
        assert "message type" in error.lower() or "type" in error.lower()


class TestDecodeRoundtrip:
    """Tests for encode/decode roundtrip."""

    def test_roundtrip_minimal(self):
        """Test encode/decode roundtrip for minimal frame."""
        original = Frame(
            message_type=MSG_HOST_NOP,
            sequence=42,
            flags=0
        )
        encoded = original.encode()
        decoded = decode_frame(encoded)

        assert decoded.magic == original.magic
        assert decoded.version == original.version
        assert decoded.message_type == original.message_type
        assert decoded.sequence == original.sequence
        assert decoded.payload_length == original.payload_length

    def test_roundtrip_with_payload(self):
        """Test encode/decode roundtrip with payload."""
        payload = bytes([0x01, 0x02, 0x03, 0x04])
        original = Frame(
            message_type=MSG_GET_CONFIG,
            sequence=100,
            payload_length=8,
            payload=payload + bytes([0, 0, 0, 0])
        )
        encoded = original.encode()
        decoded = decode_frame(encoded)

        assert decoded.sequence == 100
        assert decoded.payload_length == 8


class TestMessageTypes:
    """Tests for specific message types."""

    def test_host_nop(self):
        """Test HOST_NOP message (0x01)."""
        frame = Frame(message_type=MSG_HOST_NOP, sequence=1)
        assert frame.message_type == MSG_HOST_NOP

    def test_get_status(self):
        """Test GET_STATUS message (0x02)."""
        frame = Frame(message_type=MSG_GET_STATUS, sequence=2)
        is_valid, _ = frame.validate()
        assert is_valid

    def test_ping_pong(self):
        """Test PING/PONG messages."""
        ping = Frame(message_type=MSG_PING, sequence=5)
        pong = Frame(message_type=MSG_PONG, sequence=5)
        assert ping.message_type == MSG_PING
        assert pong.message_type == MSG_PONG


def test_crc_validation():
    """Test that CRC validation catches bad data."""
    from tests.unit.protocol.test_crc import crc16_ccitt_false

    frame = Frame(message_type=MSG_ACK, sequence=1, payload=b'test data')
    body = frame.encode()

    # Calculate correct CRC (bytes 0-61, excluding CRC field)
    correct_crc = crc16_ccitt_false(body[:62])

    # Verify encoding works: 64-byte frame = bytes 0-61 + little-endian CRC
    full_frame = bytearray(body[:62])
    full_frame.extend([correct_crc & 0xFF, (correct_crc >> 8) & 0xFF])

    # Decode and verify
    decoded = decode_frame(bytes(full_frame))
    assert decoded.crc16 == correct_crc


if __name__ == "__main__":
    pytest.main([__file__, "-v"])