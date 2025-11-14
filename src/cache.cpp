#include "dns_resolver/DNSCache.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

namespace dns_resolver {
    DNSCache::DNSCache(size_t maxSize)
        : maxSize(maxSize), hitCount(0), missCount(0) {
            std::cout << "[CACHE] Initialized with max size: " << maxSize << std::endl;
        }

        DNSCache::~DNSCache() {
            std::lock_guard<std::mutex> lock(cacheMutex);

            cacheMap.clear();
        }

        bool DNSCache::contains(const std::string& domain){
            std::lock_guard<std::mutex> lock(cacheMutex);

            auto it = cacheMap.find(domain);
            if(it == cacheMap.end()){
                return false;
            }

            if(isExpired(it->second)) {
                cacheMap.erase(it);
                return false;
            }

            return true;
        }

        std::vector<std::string> DNSCache::get(const std::string& domain) {
            std::lock_guard<std::mutex> lock(cacheMutex);

            auto it = cacheMap.find(domain);

            if(it == cacheMap.end()){
                missCount++;
                return {};
            }

            if(isExpired(it->second)){
                cacheMap.erase(it);
                missCount++;
                return {};
            }

            hitCount++;
            std::cout << "[CACHE] HIT: " <<domain << std::endl;
            return it->second.ipAddresses;
        }


        void DNSCache::put(const std::string& domain, const std::vector<std::string>& ips, int ttl){
                            std::lock_guard<std::mutex> lock(cacheMutex);

                            if(cacheMap.size() >= maxSize && cacheMap.find(domain) == cacheMap.end()) {
                                evictOldest();
                            }

                            CacheEntry entry;
                            entry.ipAddresses = ips;
                            entry.ttl = ttl;
                            entry.expireTime = std::chrono::system_clock::now() + std::chrono::seconds(ttl);

                            cacheMap[domain] = entry;
                            std::cout << "[CACHE] STORED: " << domain << "(TTL: " << ttl    
                                    << "s, IPs:" <<ips.size() << ")" << std::endl; 

        }

        void DNSCache::remove(const std::string& domain){
            std::lock_guard<std::mutex> lock(cacheMutex);

            auto it = cacheMap.find(domain);
            if(it != cacheMap.end()){
                cacheMap.erase(it);
                std::cout << "[CACHE] REMOVED: " << domain << std::endl;
            }
        }

        void DNSCache::clear() {
            std::lock_guard<std::mutex> lock(cacheMutex);
            cacheMap.clear();
            hitCount = 0;
            missCount = 0;
            std::cout << "[CACHE] cleared all entries" << std::endl;
        }

        int DNSCache::cleanup() {
            std::lock_guard<std::mutex> lock(cacheMutex);

            int removed = 0;
            auto it = cacheMap.begin();

            while(it != cacheMap.end()){
                if(isExpired(it->second)) {
                    it = cacheMap.erase(it);
                    removed++;
                } else {
                    ++it;
                }
            }

            if(removed > 0){
                std::cout << "[CACHE] Cleanup: Removed" << removed << "expired entries" << std::endl;
            }

            return removed;
        }

        CacheStatistics DNSCache::getStatistics() const {
            std::lock_guard<std::mutex> lock(cacheMutex);

            CacheStatistics stats;
            stats.totalHits = hitCount;
            stats.totalMisses = missCount;
            stats.currentEntries = cacheMap.size();
            stats.maxEntries = maxSize;

            return stats;
        }

        void DNSCache::printCache() const {
            std::lock_guard<std::mutex> lock(cacheMutex);
            
            std::cout << "\n" << std::string(70, '=') << std::endl;
            std::cout << "DNS CACHE CONTENTS" << std::endl;
            std::cout << std::string(70, '=') << std::endl;
            
            if (cacheMap.empty()) {
                std::cout << "Cache is empty!" << std::endl;
            } else {
                std::cout << std::setw(30) << std::left << "Domain" 
                        << std::setw(20) << "IPs" 
                        << std::setw(10) << "TTL(s)"
                        << "Status" << std::endl;
                std::cout << std::string(70, '-') << std::endl;
                
                for (const auto& entry : cacheMap) {
                    bool expired = isExpired(entry.second);
                    std::string status = expired ? "EXPIRED" : "VALID";

                    std::cout << std::setw(30) << std::left << entry.first
                      << std::setw(20) << std::to_string(entry.second.ipAddresses.size())
                      << std::setw(10) << entry.second.ttl
                      << status << std::endl;
        }
    }

        std::cout << std::string(70, '=') << std::endl;
        std::cout << "Cache Size: " << cacheMap.size() << " / " << maxSize << std::endl;
        std::cout << "Hit Rate: " << std::fixed << std::setprecision(2) 
                << getStatistics().hitRate() << "%" << std::endl;
        std::cout << "Total Hits: " << hitCount << " | Total Misses: " << missCount << std::endl;
        std::cout << std::string(70, '=') << "\n" << std::endl;
    }

    size_t DNSCache::getMaxSize() const {
        std::lock_guard<std::mutex> lock(cacheMutex);
        return maxSize;
    }

    void DNSCache::setMaxSize(size_t newMaxSize) {
        std::lock_guard<std::mutex> lock(cacheMutex);
        maxSize = newMaxSize;
        std::cout << "[CACHE] Max size changed to: " << maxSize << std::endl;
    }

    bool DNSCache::isExpired(const CacheEntry& entry) const {
        auto now = std::chrono::system_clock::now();
        return now > entry.expireTime;
    }

    void DNSCache::evictOldest() {
        if (!cacheMap.empty()) {
            auto it = cacheMap.begin();
            std::cout << "[CACHE] Evicting: " << it->first << " (cache full)" << std::endl;
            cacheMap.erase(it);
        }
    }


}