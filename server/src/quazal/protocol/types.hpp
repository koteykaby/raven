#pragma once

#include <string>
#include <iostream>
#include <vector>
#include <list>
#include <any>
#include <map>
#include <variant>
#include <cstdint>

#include "stream.hpp"
namespace Quazal::Protocol
{
    class Types
    {
        public:
            struct Structure
            {
                uint8_t version;
                uint32_t content_length;
            };
            struct AnyDataHolder{
                Structure base;
                uint32_t length;
                std::vector<uint8_t> object_data;
            };
            struct ResultRange
            {
                Structure base;
                uint32_t m_uiOffset;
                uint32_t m_uiSize;
            };
            struct RVConnectionData
            {
                Structure base;
                std::string m_urlRegularProtocols;
                std::list<uint8_t> m_lstSpecialProtocols;
                std::string m_urlSpecialProtocols;
            };
            struct DateTime
            {
                uint16_t year;
                uint8_t month;
                uint8_t day;
                uint8_t hour;
                uint8_t minute;
                uint8_t second;
            };
            
            using VariantTypes = std::variant<
                std::monostate,
                int64_t, 
                double, 
                bool, 
                std::string, 
                DateTime,  
                uint64_t
            >;
            void string_encode(Stream& stream,std::string str);
            std::string string_decode(Stream& stream);

            void buffer_encode(Stream& stream,std::vector<uint8_t> value);
            std::vector<uint8_t> buffer_decode(Stream& stream);

            void qbuffer_encode(Stream& stream, std::vector<uint8_t> value);
            std::vector<uint8_t> qbuffer_decode(Stream& stream);

            template<typename T>
            void list_encode(Stream& stream,std::list<T> list){
                stream.Write<uint32_t>(list.size());
                for (auto iter = numbers.begin(); iter != numbers.end(); iter++)
                {
                    stream.Write<T>(*iter);
                }
                return stream.Buffer;
            }
            template<typename T>
            std::list<T> list_decode(Stream& stream){
                std::list<T> out;
                uint32_t length = stream.Read<uint32_t>();
                for (int i = 0; i < length; i++)
                {
                    out.push_back(stream.Read<T>());
                }
                return out;
            }

            template<typename Key, typename Value>
            std::vector<uint8_t> map_encode(Stream& stream,std::map<Key,Value> value){
                stream.Write<uint32_t>(value.size());
                for (const auto& [key, map_value] : value)
                {
                    stream.Write<Key>(key);
                    stream.Write<Value>(map_value);
                }
            }
            template<typename Key, typename Value>
            std::map<Key,Value> map_decode(Stream& stream){
                std::map<Key, Value> map;
                uint32_t length = stream.Read<uint32_t>();
                for (uint32_t i = 0; i < length; i++)
                {
                    map[stream.Read<Key>()] = stream.Read<Value>();
                }
                return map;
            }
            
            void PID_encode(Stream& stream,uint32_t PID);
            uint32_t PID_decode(Stream& stream);

            void result_encode(Stream& stream,uint32_t value);
            uint32_t result_decode(Stream& stream);

            void dateTime_encode(Stream& stream, DateTime value);
            DateTime dateTime_decode(Stream& stream);
            
            void URL_encode(Stream& stream,std::string str);
            std::string URL_decode(Stream& stream);

            void variant_encode(Stream& stream, VariantTypes value);
            VariantTypes variant_decode(Stream& stream);

            void anyDataHolder_encode(Stream& stream,AnyDataHolder value);
            AnyDataHolder anyDataHolder_decode(Stream& stream);

            void resultRange_encode(Stream& stream,ResultRange value);
            ResultRange resultRange_decode(Stream& stream);

            void RVConnectionData_encode(Stream& stream,RVConnectionData value);
            RVConnectionData RVConnectionData_decode(Stream& stream);
    };
    
}