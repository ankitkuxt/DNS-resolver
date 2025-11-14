#ifndef DNS_RESOLVER_DNS_RESOLVER_H
#define DNS_RESOLVER_DNS_RESOLVER_H

#include "query_handler.h"
#include "recursive_resolver.h"
#include <string>
#include <vector>
#include "DNSCache.h"

namespace dns_resolver {
    class DNSResolver {
    public:
        DNSResolver(size_t cacheSize = 1000);
        ~DNSResolver();


        std::vector<std::string> resolve(const std::string& domain);

        std::string resolveAsString(const std::string& domain);

        std::vector<std::string> resolveIPv4(const std::string& domain);

        std::vector<std::string> resolveRecursive(const std::string& domain);
        
        ResolutionResult resolveRecursiveDetailed(const std::string& domain);

        std::vector<std::string> resolveIPv6(const std::string& domain);

        CacheStatistics getCacheStats() const;

        void printCache() const;

        void clearCache();

        int cleanupCache();

    private:
        QueryHandler queryHandler;
        DNSCache cache;
        RecursiveResolver recursiveResolver;
    };
}

#endif