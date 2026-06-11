#include <iostream>

#include "types.hpp"
#include "stream.hpp"

namespace Quazal::Protocol
{
    void Types::string_encode(Stream& stream,std::string str){
        stream.Write<uint16_t>(str.length());
        stream.Write<std::string>(str);
    }
    std::string Types::string_decode(Stream& stream){
        uint16_t length = stream.Read<uint16_t>();
        std::vector<uint8_t> bytes = stream.ReadBytes(length);
        std::string str(reinterpret_cast<const char*>(bytes.data()));
        return str;
    }
    std::vector<uint8_t> Types::buffer_decode(Stream& stream){
        uint32_t length = stream.Read<uint32_t>();
        std::vector<uint8_t> out = stream.ReadBytes(length);
        return out;
    }
    void Types::buffer_encode(Stream& stream,std::vector<uint8_t> value){
        stream.Write<uint32_t>(value.size());
        stream.WriteBytes(value.data(),value.size());
    }
    void Types::qbuffer_encode(Stream& stream,std::vector<uint8_t> value){
        stream.Write<uint16_t>(value.size());
        stream.WriteBytes(value.data(),value.size());
    }
    std::vector<uint8_t> Types::qbuffer_decode(Stream& stream){
        uint32_t length = stream.Read<uint16_t>();
        std::vector<uint8_t> out = stream.ReadBytes(length);
        return out;
    }
    void Types::PID_encode(Stream& stream,uint32_t PID){
        stream.Write<uint32_t>(PID);
    }
    uint32_t Types::PID_decode(Stream& stream){
        return stream.Read<uint32_t>();
    }
    uint32_t Types::result_decode(Stream& stream){
        return stream.Read<uint32_t>();
    }
    void Types::result_encode(Stream& stream,uint32_t value){
        stream.Write<uint32_t>(value);
    }
    void Types::dateTime_encode(Stream& stream, DateTime value){
        uint64_t out = value.second 
        | (value.minute << 6) 
        | (value.hour << 12) 
        | (value.day << 17) 
        | (value.month << 22) 
        | (value.year << 26);
        stream.Write<uint64_t>(out);
    }
    Types::DateTime Types::dateTime_decode(Stream& stream){
        uint64_t value = stream.Read<uint64_t>();
        DateTime time;
        time.second = value & 63;
        time.minute = (value >> 6) & 63;
        time.hour = (value >> 12) & 31;
        time.day = (value >> 17) & 31;
        time.month = (value >> 22) & 15;
        time.year = value >> 26;
        return time;
    }
    void Types::URL_encode(Stream& stream,std::string str){
        return string_encode(stream,str);
    }
    std::string Types::URL_decode(Stream& stream){
        return string_decode(stream);
    }

    template<class... Ts> struct overloaded : Ts... { using Ts::operator()...; };
    template<class... Ts> overloaded(Ts...) -> overloaded<Ts...>;
    void Types::variant_encode(Stream& stream, VariantTypes value){
        std::visit(overloaded {
        [this,&stream](DateTime arg) { 
            stream.Write<uint8_t>(5);
            dateTime_encode(stream,arg);
        },
        [this,&stream](std::string arg) { 
            stream.Write<uint8_t>(4);
            string_encode(stream,arg);
        },
        [&stream, &value](auto arg) {
            stream.Write<uint8_t>(value.index());
            stream.Write<decltype(arg)>(arg); 
        }
        }, value);
    }
    Types::VariantTypes Types::variant_decode(Stream& stream){
        uint8_t type = stream.Read<uint8_t>();
        switch (type)
        {
        case 0: return std::monostate{};
        case 1: return stream.Read<int64_t>();
        case 2: return stream.Read<double>();
        case 3: return stream.Read<bool>();
        case 4: return string_decode(stream);
        case 5: return dateTime_decode(stream);
        case 6: return stream.Read<uint64_t>();
        default:
            break;
        }
    }
    void Types::resultRange_encode(Stream& stream,ResultRange value){
        stream.Write<ResultRange>(value);
    }
    Types::ResultRange Types::resultRange_decode(Stream& stream){
        return stream.Read<ResultRange>();
    }
    void Types::RVConnectionData_encode(Stream& stream,RVConnectionData value){
        URL_encode(stream, value.m_urlRegularProtocols);
        list_encode<uint8_t>(stream,value.m_lstSpecialProtocols);
        URL_encode(stream, value.m_urlSpecialProtocols);
    }
    Types::RVConnectionData Types::RVConnectionData_decode(Stream& stream){
        RVConnectionData out;
        out.m_urlRegularProtocols = URL_decode(stream);
        out.m_lstSpecialProtocols = list_decode<uint8_t>(stream);
        out.m_urlSpecialProtocols = URL_decode(stream);
    }
    void Types::anyDataHolder_encode(Stream& stream,Types::AnyDataHolder value){
        stream.Write<Structure>(value.base);
        stream.Write<uint32_t>(value.length);
        buffer_encode(stream,value.object_data);
    }
    Types::AnyDataHolder Types::anyDataHolder_decode(Stream& stream){
        Types::AnyDataHolder data;
        data.base = stream.Read<Types::Structure>();
        data.length = stream.Read<uint32_t>();
        data.object_data = buffer_decode(stream);
        return data;
    }
}