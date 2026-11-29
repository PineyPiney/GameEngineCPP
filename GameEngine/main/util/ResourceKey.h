#pragma once

#include <iostream>
#include <string>
#include <algorithm>

namespace pge {

    class ResourceKey {

    public:

        static inline std::string prepareKey(const std::string& s) {
            std::string dst = s;
            std::replace(dst.begin(), dst.end(), '\\', '/');
            std::replace(dst.begin(), dst.end(), ';', '/');
            return dst;
        }

        const std::string key;

        ResourceKey(const std::string& key) : key(prepareKey(key)) {}

        ResourceKey() : key("") {}

        friend bool operator<(const ResourceKey& lhs, const ResourceKey& rhs) {
            return lhs.key < rhs.key;
        }

        // Equals is used for any other occasions where it doesn't use the HashCode
        bool operator==(const ResourceKey& other) {
            return key == other.key;
        }

        std::ostream& operator<<(std::ostream& str) {
            str << "ResourceKey[" << key << "]";
            return str;
        }
    };
}

//namespace std {
//    template<> struct less<pge::ResourceKey> {
//        bool operator() (const pge::ResourceKey& lhs, const pge::ResourceKey& rhs) const {
//            return lhs.key < rhs.key;
//        }
//    };
//}