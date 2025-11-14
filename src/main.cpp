#include "dns_resolver/dns_resolver.h"
#include <iostream>
#include <iomanip>
#include <thread>
#include <chrono>

using namespace dns_resolver;

// void printResults(const std::string& domain, const std::vector<std::string>& results) {
//     std::cout << "\n" << std::string(50, '=') << std::endl;
//     std::cout << "Domain: " << domain << std::endl;
//     std::cout << std::string(50, '=') << std::endl;
    
//     if (results.empty()) {
//         std::cout << "ERROR: No IP addresses found!" << std::endl;
//     } else {
//         std::cout << "Resolved IP Address(es):" << std::endl;
//         for (size_t i = 0; i < results.size(); ++i) {
//             std::cout << "  [" << (i + 1) << "] " << results[i] << std::endl;
//         }
//     }
//     std::cout << std::string(50, '=') << std::endl;
// }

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
    std::cout << "\n╔══════════════════════════════════════════════╗" << std::endl;
    std::cout << "║   DNS Resolver - Day 4 Testing                 ║" << std::endl;
    std::cout << "║   Query Handling with Poco Libraries           ║" << std::endl;
    std::cout << "╚══════════════════════════════════════════════╝\n" << std::endl;

    DNSResolver resolver(100);

    std::cout << "\n" << std::string(70, '=') << std::endl;
    std::cout << "TEST 1: Simple Recursive Queries" << std::endl;
    std::cout << std::string(70, '=') << std::endl;

    // Test cases
    std::vector<std::string> testDomains = {
        "www.google.com",
        "www.github.com",
        "www.stackoverflow.com",
        "google.com",
        "localhost"
    };

    std::cout << "\n--- Testing Standard DNS Resolution (A Records) ---\n" << std::endl;
    
    // for (const auto& domain : testDomains) {
    //     try {
    //         std::vector<std::string> results = resolver.resolve(domain);
    //         printResults(domain, results);
    //     } catch (const std::exception& ex) {
    //         std::cout << "Exception: " << ex.what() << std::endl;
    //     }

    //     std::this_thread::sleep_for(std::chrono::milliseconds(500));
    // }
    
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
    
    
    // for (const auto& domain : testDomains) {
    //     try {
    //         auto start = std::chrono::high_resolution_clock::now();
    //         std::vector<std::string> results = resolver.resolve(domain);
    //         auto end = std::chrono::high_resolution_clock::now();
            
    //         auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            
    //         printResults(domain, results);
    //         std::cout << "Resolution time: " << duration.count() << " microseconds" << std::endl;
    //     } catch (const std::exception& ex) {
    //         std::cout << "Exception: " << ex.what() << std::endl;
    //     }
    //     std::this_thread::sleep_for(std::chrono::milliseconds(500));
    // }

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


    // ==================== TEST 3: Cache Recursive Queries ====================
    std::cout << "\n\n" << std::string(70, '=') << std::endl;
    std::cout << "TEST 3: Cache Recursive Queries" << std::endl;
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

    // ==================== TEST 4: Error Handling - Non-existent Domains ====================
    std::cout << "\n\n" << std::string(70, '=') << std::endl;
    std::cout << "TEST 4: Error Handling - Non-existent/Invalid Domains" << std::endl;
    std::cout << std::string(70, '=') << std::endl;
    
    std::vector<std::string> invalidDomains = {
        "this-domain-does-not-exist-12345.com",
        "invalid..domain.com",
        "nonexistentsubdomain.example.org"
    };

    for (const auto& domain : invalidDomains) {
        try {
            std::cout << "\n[TEST] Attempting to resolve invalid domain: " << domain << std::endl;
            auto result = resolver.resolveRecursiveDetailed(domain);
            printResolutionResult(domain, result);
            
        } catch (const std::exception& ex) {
            std::cout << "[ERROR] Exception caught: " << ex.what() << std::endl;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    // ==================== TEST 4: Mixed New and Cached ====================
    // std::cout << "\n" << std::string(60, '=') << std::endl;
    // std::cout << "TEST 4: Mixed New and Cached Queries" << std::endl;
    // std::cout << std::string(60, '=') << std::endl;


    // std::vector<std::string> mixedDomains = {
    //     "www.google.com",           // Cached
    //     "www.wikipedia.org",         // New
    //     "www.github.com",            // Cached
    //     "www.amazon.com"             // New
    // };

    // for (const auto& domain : mixedDomains) {
    //     try {
    //         std::vector<std::string> results = resolver.resolve(domain);
    //         printResults(domain, results);
    //     } catch (const std::exception& ex) {
    //         std::cout << "Exception: " << ex.what() << std::endl;
    //     }
    //     std::this_thread::sleep_for(std::chrono::milliseconds(500));
    // }

    // printCacheStats(resolver);

    std::cout << "\n" << std::string(70, '=') << std::endl;
    std::cout << "TEST 5: Cache Overview" << std::endl;
    std::cout << std::string(70, '=') << std::endl;
    
    resolver.printCache();

    std::cout << "\n\n" << std::string(70, '=') << std::endl;
    std::cout << "TEST 6: Performance Comparison - Cached vs Non-cached" << std::endl;
    std::cout << std::string(70, '=') << std::endl;
    
    std::string perfTestDomain = "www.google.com";
    
    // Clear cache first
    resolver.clearCache();
    
    // First resolution (non-cached)
    std::cout << "\n[PERF] First resolution (will query DNS)..." << std::endl;
    auto start1 = std::chrono::high_resolution_clock::now();
    resolver.resolveRecursive(perfTestDomain);
    auto end1 = std::chrono::high_resolution_clock::now();
    auto time1 = std::chrono::duration_cast<std::chrono::milliseconds>(end1 - start1);
    
    // Second resolution (cached)
    std::cout << "[PERF] Second resolution (from cache)..." << std::endl;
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

    // // ==================== TEST 5: Cache Cleanup ====================
    // std::cout << "\n\n" << std::string(60, '=') << std::endl;
    // std::cout << "TEST 5: Cache Cleanup" << std::endl;
    // std::cout << std::string(60, '=') << std::endl;
    
    // std::cout << "\nCleaning up expired entries...\n" << std::endl;
    // int cleaned = resolver.cleanupCache();
    // std::cout << "Removed: " << cleaned << " expired entries\n" << std::endl;

    // // ==================== TEST 6: Clear Cache ====================
    // std::cout << "\n" << std::string(60, '=') << std::endl;
    // std::cout << "TEST 6: Clear Cache" << std::endl;
    // std::cout << std::string(60, '=') << std::endl;
    
    // resolver.clearCache();
    // resolver.printCache();

    // printCacheStats(resolver);

    // std::cout << "\n✓ Day 3 Testing Complete!\n" << std::endl;

    // return 0;

    // // Test IPv4-only resolution
    // std::cout << "\n\n--- Testing IPv4-Only Resolution ---\n" << std::endl;
    // {
    //     std::string domain = "www.google.com";
    //     auto ipv4Results = resolver.resolveIPv4(domain);
    //     printResults(domain + " (IPv4)", ipv4Results);
    // }

    // // Test IPv6-only resolution
    // std::cout << "\n--- Testing IPv6-Only Resolution ---\n" << std::endl;
    // {
    //     std::string domain = "www.google.com";
    //     auto ipv6Results = resolver.resolveIPv6(domain);
    //     printResults(domain + " (IPv6)", ipv6Results);
    // }

    // // Test string output
    // std::cout << "\n--- String Output Format ---\n" << std::endl;
    // {
    //     std::string domain = "www.google.com";
    //     std::string result = resolver.resolveAsString(domain);
    //     std::cout << "Domain: " << domain << std::endl;
    //     std::cout << "Result: " << result << std::endl;
    // }

}
