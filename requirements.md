# DNS Resolver Project - Requirements & Architecture

## Project Overview

**Project Name:** C++ DNS Resolver with Poco Libraries  
**Duration:** 7 Days  
**Objective:** Build an efficient DNS resolver that can resolve domain names to IP addresses with caching and recursive resolution capabilities.

---

## Project Requirements

### 1. Functional Requirements

#### 1.1 DNS Query Resolution
- **Requirement:** Resolve domain names to IP addresses (IPv4 - A records and IPv6 - AAAA records)
- **Scope:** Support both simple and complex domain hierarchies
- **Input:** Domain name as string (e.g., "www.google.com")
- **Output:** IP address(es) or error message
- **Priority:** HIGH

#### 1.2 Caching Mechanism
- **Requirement:** Implement in-memory cache for resolved addresses
- **Features:**
  - Store resolved domains with their IP addresses
  - Support TTL (Time-To-Live) expiration
  - Automatic cache invalidation after TTL expires
  - Check cache before making new DNS queries
- **Priority:** HIGH

#### 1.3 Recursive Resolution
- **Requirement:** Support recursive DNS queries
- **Features:**
  - Query root nameservers
  - Follow referrals through TLD and authoritative nameservers
  - Handle multi-level domain hierarchies
  - Support both iterative and recursive query modes
- **Priority:** HIGH

#### 1.4 Error Handling
- **Requirement:** Handle various DNS error conditions gracefully
- **Error Types:**
  - NXDOMAIN (domain doesn't exist)
  - SERVFAIL (server failure)
  - TIMEOUT (no response from server)
  - Connection errors
  - Invalid domain format
- **Behavior:** Return meaningful error messages to users
- **Priority:** HIGH

#### 1.5 DNS Record Support
- **Minimum Requirements:** Support A and AAAA records
- **Future Support:** CNAME, MX, NS, TXT, SOA records
- **Priority:** HIGH (A/AAAA), MEDIUM (others)

#### 1.6 Performance Optimization
- **Requirement:** Optimize response time and resource utilization
- **Metrics:** Cache hits should respond in milliseconds
- **Goals:** Reduce redundant queries through caching
- **Priority:** MEDIUM

---

### 2. Non-Functional Requirements

#### 2.1 Code Quality
- Use modern C++ (C++17 standard)
- Follow SOLID principles
- Modular and maintainable code structure
- Comprehensive comments and documentation

#### 2.2 Portability
- Target: Windows with Visual Studio 2022
- Use vcpkg for dependency management
- Potential for future cross-platform support

#### 2.3 Logging
- Implement logging for debugging and monitoring
- Log DNS queries, cache hits/misses, and errors
- Support configurable log levels

#### 2.4 Testing
- Unit tests for individual DNS functions
- Integration tests for complete resolution process
- Test with various domain names

---

## Architecture Design

### High-Level Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                  DNS Resolver Application                   │
├─────────────────────────────────────────────────────────────┤
│                                                             │
│  ┌──────────────────────────────────────────────────────┐ │
│  │              User Interface / Main                   │ │
│  │  - Accept domain name input                          │ │
│  │  - Display IP addresses or errors                    │ │
│  └───────────────────┬──────────────────────────────────┘ │
│                      │                                     │
│  ┌──────────────────▼──────────────────────────────────┐ │
│  │        DNS Resolver Core Engine                     │ │
│  │  - Orchestrate resolution process                   │ │
│  │  - Handle recursive queries                         │ │
│  └───┬──────────────────────────────────────────┬──────┘ │
│      │                                          │         │
│  ┌───▼─────────────────┐  ┌───────────────────▼──────┐  │
│  │  Cache Manager      │  │ DNS Query Handler        │  │
│  │  - Check cache      │  │ - Build DNS packets      │  │
│  │  - Store results    │  │ - Send UDP queries       │  │
│  │  - Manage TTL       │  │ - Parse responses        │  │
│  └─────────────────────┘  │ - Handle timeouts        │  │
│                           └─────────────────────────┘  │
│                                                        │
│  ┌────────────────────────────────────────────────────┐ │
│  │           Poco C++ Library Integration             │ │
│  │  - DNS::hostByName() for simple lookups           │ │
│  │  - Network utilities for UDP communication        │ │
│  │  - Exception handling                             │ │
│  └────────────────────────────────────────────────────┘ │
│                                                         │
└─────────────────────────────────────────────────────────┘
```

---

### Project Structure

```
dns-resolver/
├── CMakeLists.txt                 # CMake configuration
├── include/
│   └── dns_resolver/
│       ├── dns_resolver.h         # Main resolver class
│       ├── cache.h                # Cache manager
│       ├── query_handler.h        # DNS query handling
│       └── common.h               # Common types and utilities
├── src/
│   ├── main.cpp                   # Main entry point
│   ├── dns_resolver.cpp           # Resolver implementation
│   ├── cache.cpp                  # Cache implementation
│   └── query_handler.cpp          # Query handler implementation
├── tests/
│   └── dns_test.cpp               # Test cases
├── dns_notes.md                   # DNS concepts documentation
├── requirements.md                # This file
└── build/                         # Build output directory
```

---

### Component Design

#### 1. DNS Resolver Core (`dns_resolver.h/cpp`)
**Responsibilities:**
- Orchestrate the DNS resolution process
- Manage cache lookup and updates
- Handle recursive query logic
- Coordinate with query handler

**Key Methods:**
```cpp
class DNSResolver {
    // Resolve domain name to IP address
    std::vector<std::string> resolve(const std::string& domain);
    
    // Check cache and resolve if not cached
    std::vector<std::string> resolveWithCache(const std::string& domain);
    
    // Clear cache
    void clearCache();
};
```

#### 2. Cache Manager (`cache.h/cpp`)
**Responsibilities:**
- Store resolved domain-to-IP mappings
- Implement TTL-based expiration
- Provide cache lookup and update operations

**Key Methods:**
```cpp
class DNSCache {
    // Check if domain is in cache
    bool contains(const std::string& domain);
    
    // Get cached IP addresses
    std::vector<std::string> get(const std::string& domain);
    
    // Store resolution result
    void put(const std::string& domain, const std::vector<std::string>& ips, int ttl);
    
    // Clear expired entries
    void cleanup();
};
```

#### 3. Query Handler (`query_handler.h/cpp`)
**Responsibilities:**
- Construct DNS query packets
- Send queries to DNS servers
- Parse DNS responses
- Handle timeouts and retries

**Key Methods:**
```cpp
class DNSQueryHandler {
    // Send DNS query and get response
    std::vector<std::string> queryDNS(const std::string& domain, const std::string& server);
    
    // Build DNS query packet
    std::string buildQuery(const std::string& domain);
    
    // Parse DNS response
    std::vector<std::string> parseResponse(const std::string& response);
};
```

#### 4. Utility Functions (`common.h`)
- DNS packet structure definitions
- Error codes and exceptions
- Helper functions for domain parsing
- Logging utilities

---

## Implementation Timeline

### Day 1: Project Setup and DNS Basics ✓ COMPLETED
- ✓ Project setup with CMake and Poco
- ✓ Development environment configuration
- ✓ DNS concepts study
- ✓ Requirements and architecture definition

### Day 2: DNS Query Handling
- [ ] Implement DNS query construction
- [ ] Integrate Poco for DNS queries
- [ ] Parse DNS responses
- [ ] Test basic DNS queries

### Day 3: Caching Mechanism
- [ ] Design and implement cache data structure
- [ ] Implement TTL-based expiration
- [ ] Cache hit/miss handling
- [ ] Test caching with repeated queries

### Day 4: Recursive Resolution
- [ ] Implement recursive query logic
- [ ] Handle multi-level domain hierarchies
- [ ] Implement error handling and retries
- [ ] Test with complex domain names

### Day 5: Testing, Documentation, and Optimization
- [ ] Comprehensive testing
- [ ] Performance optimization
- [ ] Documentation completion
- [ ] Final presentation/summary

---

## Technologies & Dependencies

| Technology | Purpose | Version |
|-----------|---------|---------|
| C++ | Programming language | C++17 |
| CMake | Build system | 3.14+ |
| Poco | Networking library | 1.14.1 |
| Visual Studio | IDE | 2022 Community |
| vcpkg | Package manager | Latest |
| Windows | Operating system | Windows 10+ |

---

## Success Criteria

### Functionality
- [ ] Successfully resolve domain names to IP addresses
- [ ] Cache working with TTL expiration
- [ ] Recursive resolution functioning correctly
- [ ] Comprehensive error handling implemented

### Code Quality
- [ ] Code follows C++ best practices
- [ ] Well-documented and commented
- [ ] Modular and maintainable structure
- [ ] No memory leaks or resource issues

### Performance
- [ ] Cached queries return in < 1ms
- [ ] Network queries complete in reasonable time (2-5 seconds)
- [ ] Efficient memory utilization
- [ ] Cache hit rate > 80% for repeated queries

### Testing
- [ ] All core functions tested
- [ ] Error cases handled properly
- [ ] Works with various domain types (.com, .org, .net, etc.)
- [ ] Handles edge cases gracefully

---

## Risk Management

| Risk | Probability | Impact | Mitigation |
|------|-------------|--------|-----------|
| DNS packet format complexity | Medium | High | Study RFC 1035 early |
| Network connectivity issues | Medium | High | Implement robust error handling |
| TTL management complexity | Low | Medium | Design cache carefully |
| Performance optimization | Medium | Medium | Profile and optimize incrementally |

---

## Notes & Observations

1. **Poco Limitations:** Poco's high-level DNS functions are limited; may need lower-level socket programming for advanced features.
2. **DNS Security:** This implementation focuses on basic DNS; DNSSEC validation is out of scope for this project.
3. **Scalability:** Current design is suitable for single-threaded client applications; multi-threading can be added in future versions.
4. **Caching Strategy:** Simple in-memory cache; persistent caching can be added later.

---

## Revision History

| Date | Version | Changes | Author |
|------|---------|---------|--------|
| 2025-11-11 | 1.0 | Initial requirements and architecture | DNS Resolver Team |

