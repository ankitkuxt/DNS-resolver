#ifndef DNS_RESOLVER_CACHE_H
#define DNS_RESOLVER_CACHE_H

#include <string>
#include <vector>
#include <map>
#include <chrono>
#include <mutex>

namespace dns_resolver {
    struct CacheEntry {
        std::vector<std::string> ipAddresses;
        int ttl;
        std::chrono::system_clock::time_point expireTime;
    };

    struct CacheStatistics {
        int totalHits;
        int totalMisses;
        int currentEntries;
        int maxEntries;

        double hitRate() const {
            int total = totalHits + totalMisses;
            if(total == 0) return 0.0;
            return (static_cast<double>(totalHits)/total)*100.0;
        }
    };

    class DNSCache {
        public:
            explicit DNSCache(size_t maxSize = 1000);
            ~DNSCache();

            bool contains(const std::string& domain);

            std::vector<std::string> get(const std::string& domain);

            void put(const std::string& domain, 
                     const std::vector<std::string>& ips, 
                     int ttl);

            void remove(const std::string& domain);

            void clear();

            int cleanup();

            CacheStatistics getStatistics() const;

            void printCache() const;

            size_t getMaxSize() const;

            void setMaxSize(size_t maxSize);
    private:
        std::map<std::string, CacheEntry> cacheMap;
        size_t maxSize;
        mutable std::mutex cacheMutex;

        mutable int hitCount;
        mutable int missCount;

        bool isExpired(const CacheEntry& entry) const;

        void evictOldest();
    };
}

#endif