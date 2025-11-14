#include "dns_resolver/dns_resolver.h"
#include <sstream>
#include <iostream>
#include <chrono>

namespace dns_resolver {
    DNSResolver::DNSResolver(size_t cacheSize) : queryHandler(), cache(cacheSize), recursiveResolver() {
        std::cout << "[RESOLVER] Initialized with cache size: " << cacheSize << std::endl;
    }

    DNSResolver::~DNSResolver(){

    }

    std::vector<std::string> DNSResolver::resolve(const std::string& domain){
        std::cout << "[RESOLVER] Resolving: " << domain << std::endl;

        if(cache.contains(domain)){
            std::cout << "[RESOLVER] Found in Cache!" << std::endl;
            return cache.get(domain);
        }

        std::cout << "[RESOLVER] Not in Cache, querying DNS Server..." << std::endl;

        std::vector <std::string> results = queryHandler.queryDNS(domain);  

        if(!results.empty()){
            cache.put(domain, results, 300);
        }

        return results;
    }

    std::string DNSResolver::resolveAsString(const std::string& domain){
        std::vector<std::string> ips = resolve(domain);
        if(ips.empty()){
            return "ERROR: Could not resolve domain";
        }

        std::stringstream ss;
        for(size_t i = 0; i < ips.size(); ++i){
            ss << ips[i];
            if(i < ips.size() - 1){
                ss << ", ";
            }
        }

        return ss.str();
    }


    std::vector<std::string> DNSResolver::resolveIPv4(const std::string& domain){
        std::cout << "[RESOLVER] Resolving IPv4: " << domain << std::endl;
        return queryHandler.queryA(domain);
    }

    std::vector<std::string> DNSResolver::resolveIPv6(const std::string& domain){
        std::cout << "[RESOLVER] Resolving IPv6:" << domain << std::endl;
        return queryHandler.queryAAAA(domain);
    }

    std::vector<std::string> DNSResolver::resolveRecursive(const std::string& domain) {
        std::cout << "\n[RESOLVER] Starting recursive resolution for: " << domain << std::endl;
    
        if (cache.contains(domain)) {
            std::cout << "[RESOLVER] Found in cache!" << std::endl;
            return cache.get(domain);
        }

        ResolutionResult result = recursiveResolver.resolveRecursive(domain, 1);  // Query type A

        if (result.successful && !result.addresses.empty()) {
            cache.put(domain, result.addresses, 300);
        }

        return result.addresses;
    }

    ResolutionResult DNSResolver::resolveRecursiveDetailed(const std::string& domain) {
        std::cout << "\n[RESOLVER] Starting detailed recursive resolution for: " << domain << std::endl;
        
        // Check cache first
        if (cache.contains(domain)) {
            std::cout << "[RESOLVER] Found in cache!" << std::endl;
            std::vector<std::string> cached = cache.get(domain);
            return {true, cached, ResponseCode::NoError, 0, ""};
        }
        
        // Perform recursive resolution
        auto start = std::chrono::high_resolution_clock::now();
        ResolutionResult result = recursiveResolver.resolveRecursive(domain, 1);
        auto end = std::chrono::high_resolution_clock::now();
        
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

        std::cout << "\n[RESOLUTION] Resolution completed in " << duration.count() << "ms" << std::endl;
        std::cout << "[RESOLUTION] Success: " << (result.successful ? "Yes" : "No") << std::endl;
        std::cout << "[RESOLUTION] Hops: " << result.queryCount << std::endl;
        std::cout << "[RESOLUTION] Addresses found: " << result.addresses.size() << std::endl;

        if (result.successful && !result.addresses.empty()) {
            cache.put(domain, result.addresses, 300);
        }
        
        return result;
    }



    CacheStatistics DNSResolver::getCacheStats() const {
        return cache.getStatistics();
    }

    void DNSResolver::printCache() const {
        cache.printCache();
    }

    void DNSResolver::clearCache() {
        cache.clear();
    }

    int DNSResolver::cleanupCache() {
        return cache.cleanup();
    }
}