#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>
#include <string>
#include <iostream>
#include <cstring>

class Stream
{
private:
    std::vector<uint8_t> Buffer;
    size_t Pos;

    void Error(const char* msg) const
    {
        std::cout << "[Stream] ERROR: " << msg << "\n";
    }

public:
    Stream(const std::vector<uint8_t>& data);
    Stream();

    const std::vector<uint8_t>& GetData() const;
    size_t GetPos() const;
    void SetPos(size_t newPos);

    template<typename T>
    T Read()
    {
        if (Pos + sizeof(T) > Buffer.size()) {
            Error("not enough data to Read()");
            return T{};
        }

        T value;
        std::memcpy(&value, Buffer.data() + Pos, sizeof(T));
        Pos += sizeof(T);
        return value;
    }

    std::vector<uint8_t> ReadBytes(size_t size);
    void Skip(size_t bytes);
    size_t Remaining() const;

    template<typename T>
    void Write(const T& value)
    {
        if (Buffer.capacity() < Buffer.size() + sizeof(T))
            Buffer.reserve(Buffer.size() + sizeof(T) + 1024);

        const uint8_t* bytes = reinterpret_cast<const uint8_t*>(&value);
        Buffer.insert(Buffer.end(), bytes, bytes + sizeof(T));
    }

    void WriteBytes(const uint8_t* data, size_t size);
    void WriteVector(const std::vector<uint8_t>& data);

    void Clear();
};