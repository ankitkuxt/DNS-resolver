#ifndef DNS_RESOLVER_QUERY_HANDLER_H
#define DNS_RESOLVER_QUERY_HANDLER_H

#include <string>
#include <vector>
#include <cstdint>

namespace dns_resolver {
    enum class QueryType : uint16_t {
        A = 1,
        NS = 2,
        CNAME = 5,
        SOA = 6,
        MX = 15,
        AAAA = 28
    };

    enum class QueryClass: uint16_t {
        IN = 1
    };

    struct DNSRecord {
        std::string name;
        QueryType type;
        QueryClass dnsClass;
        uint32_t ttl;
        std::string data;
    };

    class QueryHandler {
        public:
            QueryHandler();
            ~QueryHandler();

            /**
     * Query a DNS server for a domain name
     * @param domain Domain name to resolve (e.g., "www.google.com")
     * @param dnsServer DNS server IP address (default: 8.8.8.8 - Google DNS)
     * @return Vector of resolved IP addresses
     */

     std::vector<std::string> queryDNS(const std::string& domain, const std::string& dnsServer = "8.8.8.8");

     std::vector<std::string> queryA(const std::string& domain, const std::string& dnsServer = "8.8.8.8");

     std::vector<std::string> queryAAAA(const std::string& domain, const std::string& dnsServer = "8.8.8.8");

     private:
        std::string domainNameToWireFormat(const std::string& domain);

        std::vector<DNSRecord> parseResponse(const std::vector<uint8_t>& response);

        std::vector<std::string> extractIPAddresses(const std::vector<DNSRecord>& records);
    };
}

#endif