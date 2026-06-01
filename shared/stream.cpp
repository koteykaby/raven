#include "stream.hpp"

Stream::Stream(const std::vector<uint8_t>& data)
    : Buffer(data), Pos(0)
{
}

Stream::Stream()
    : Pos(0)
{
}

const std::vector<uint8_t>& Stream::GetData() const
{
    return Buffer;
}

size_t Stream::GetPos() const
{
    return Pos;
}

void Stream::SetPos(size_t newPos)
{
    if (newPos > Buffer.size()) {
        Error("SetPos() out of range");
        return;
    }

    Pos = newPos;
}

std::vector<uint8_t> Stream::ReadBytes(size_t size)
{
    if (Pos + size > Buffer.size()) {
        Error("not enough data to ReadBytes()");
        return {};
    }

    std::vector<uint8_t> result(Buffer.begin() + Pos, Buffer.begin() + Pos + size);
    Pos += size;
    return result;
}

void Stream::Skip(size_t bytes)
{
    if (Pos + bytes > Buffer.size()) {
        Error("Skip() out of range");
        return;
    }

    Pos += bytes;
}

size_t Stream::Remaining() const
{
    return Buffer.size() - Pos;
}

void Stream::WriteBytes(const uint8_t* data, size_t size)
{
    Buffer.insert(Buffer.end(), data, data + size);
}

void Stream::WriteVector(const std::vector<uint8_t>& data)
{
    Buffer.insert(Buffer.end(), data.begin(), data.end());
}

void Stream::Clear()
{
    Buffer.clear();
    Pos = 0;
}