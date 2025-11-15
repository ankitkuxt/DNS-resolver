#include "dns_resolver/dns_resolver.h"
#include <iostream>
#include <iomanip>
#include <thread>
#include <chrono>

using namespace dns_resolver;

void printResolutionResult(const std::string& domain, const ResolutionResult& result) {
    std::cout << "\n" << std::string(70, '=') << std::endl;
    std::cout << "RECURSIVE RESOLUTION RESULT" << std::endl;
    std::cout << std::string(70, '=') << std::endl;
    
    std::cout << "Domain:         " << domain << std::endl;
    std::cout << "Success:        " << (result.successful ? "✓ Yes" : "✗ No") << std::endl;
    std::cout << "Hops:           " << result.queryCount << std::endl;
    std::cout << "Response Code:  " << static_cast<int>(result.responseCode) << std::endl;
    
    if (result.successful && !result.addresses.empty()) {
        std::cout << "Addresses (" << result.addresses.size() << "):" << std::endl;
        for (size_t i = 0; i < result.addresses.size(); ++i) {
            std::cout << "  [" << (i + 1) << "] " << result.addresses[i] << std::endl;
        }
    } else {
        std::cout << "Error:          " << result.errorMessage << std::endl;
    }
    
    std::cout << std::string(70, '=') << "\n" << std::endl;
}

void printCacheStats(const DNSResolver& resolver){
    auto stats = resolver.getCacheStats();
    std::cout << "\n[STATS] Cache Statistics:" << std::endl;
    std::cout << "  Hits:    " << stats.totalHits << std::endl;
    std::cout << "  Misses:  " << stats.totalMisses << std::endl;
    std::cout << "  Entries: " << stats.currentEntries << " / " << stats.maxEntries << std::endl;
    std::cout << "  Hit Rate: " << std::fixed << std::setprecision(2) 
              << stats.hitRate() << "%" << std::endl;
}

int main() {
    std::cout << "QUERY HANDLING WITH POCO LIBRARIES" << std::endl;

    DNSResolver resolver(100);

    std::cout << "\n" << std::string(70, '=') << std::endl;
    std::cout << "Simple Recursive Queries" << std::endl;
    std::cout << std::string(70, '=') << std::endl;

    std::vector<std::string> testDomains = {
        "www.google.com",
        "www.github.com",
        "www.stackoverflow.com",
        "google.com",
        "localhost"
    };

    std::cout << "\nTesting Standard DNS Resolution (A Records)\n" << std::endl;
  
    for (const auto& domain : testDomains) {
        try {
            auto start = std::chrono::high_resolution_clock::now();
            ResolutionResult result = resolver.resolveRecursiveDetailed(domain);
            auto end = std::chrono::high_resolution_clock::now();
            
            auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
            
            printResolutionResult(domain, result);
            std::cout << "Resolution time: " << duration.count() << "ms" << std::endl;
            
        } catch (const std::exception& ex) {
            std::cout << "Exception: " << ex.what() << std::endl;
        }
        
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    std::cout << "\n\n" << std::string(70, '=') << std::endl;
    std::cout << "MultiLevel Domain Resolution" << std::endl;
    std::cout << std::string(70, '=') << std::endl;

    std::vector<std::string> multiLevelDomains = {
        "api.github.com",
        "docs.microsoft.com",
        "support.google.com"
    };


    for (const auto& domain : multiLevelDomains) {
        try {
            std::cout << "\n[TEST] Resolving multi-level domain: " << domain << std::endl;
            auto result = resolver.resolveRecursiveDetailed(domain);
            printResolutionResult(domain, result);
            
        } catch (const std::exception& ex) {
            std::cout << "Exception: " << ex.what() << std::endl;
        }
        
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    std::cout << "\n\n" << std::string(70, '=') << std::endl;
    std::cout << "Cache Recursive Queries" << std::endl;
    std::cout << std::string(70, '=') << std::endl;
    
    std::cout << "\nResolving same domains again (should be from cache)...\n" << std::endl;

    for (const auto& domain : testDomains) {
        try {
            auto start = std::chrono::high_resolution_clock::now();
            auto result = resolver.resolveRecursiveDetailed(domain);
            auto end = std::chrono::high_resolution_clock::now();
            
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            
            printResolutionResult(domain, result);
            std::cout << "Resolution time (cached): " << duration.count() << "µs" << std::endl;
            
        } catch (const std::exception& ex) {
            std::cout << "Exception: " << ex.what() << std::endl;
        }
        
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }

    printCacheStats(resolver);

    std::cout << "\n\n" << std::string(70, '=') << std::endl;
    std::cout << "ERROR HANDLING - Non-existent/Invalid Domains" << std::endl;
    std::cout << std::string(70, '=') << std::endl;
    
    std::vector<std::string> invalidDomains = {
        "this-domain-12345.com",
        "doubledot..domain.com",
        "nonexistent.example.org"
    };

    for (const auto& domain : invalidDomains) {
        try {
            std::cout << "\n\n Attempting to resolve invalid domain: " << domain << std::endl;
            auto result = resolver.resolveRecursiveDetailed(domain);
            printResolutionResult(domain, result);
            
        } catch (const std::exception& ex) {
            std::cout << "Exception caught: " << ex.what() << std::endl;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }


    std::cout << "\n" << std::string(70, '=') << std::endl;
    std::cout << "CACHE OVERVIEW" << std::endl;
    std::cout << std::string(70, '=') << std::endl;
    
    resolver.printCache();

    std::cout << "\n\n" << std::string(70, '=') << std::endl;
    std::cout << "PERFORMANCE COMPARISION - Cached vs Non-cached" << std::endl;
    std::cout << std::string(70, '=') << std::endl;
    
    std::string perfTestDomain = "www.google.com";

    resolver.clearCache();
    
    std::cout << "\nFirst resolution (will query DNS)..." << std::endl;
    auto start1 = std::chrono::high_resolution_clock::now();
    resolver.resolveRecursive(perfTestDomain);
    auto end1 = std::chrono::high_resolution_clock::now();
    auto time1 = std::chrono::duration_cast<std::chrono::milliseconds>(end1 - start1);

    std::cout << "Second resolution (from cache)..." << std::endl;
    auto start2 = std::chrono::high_resolution_clock::now();
    resolver.resolveRecursive(perfTestDomain);
    auto end2 = std::chrono::high_resolution_clock::now();
    auto time2 = std::chrono::duration_cast<std::chrono::microseconds>(end2 - start2);
    
    std::cout << "\nPerformance Results:" << std::endl;
    std::cout << "  First (DNS query):  " << time1.count() << "ms" << std::endl;
    std::cout << "  Second (cached):    " << time2.count() << "µs" << std::endl;
    std::cout << "  Improvement:        " << std::fixed << std::setprecision(1)
              << (static_cast<double>(time1.count() * 1000) / time2.count())
              << "x faster" << std::endl;

    printCacheStats(resolver);

    std::cout << "\n✓ Day 4 Testing Complete!\n" << std::endl;

    return 0;

}