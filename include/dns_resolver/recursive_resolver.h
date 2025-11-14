#ifndef DNS_RESOLVER_RECURSIVE_H
#define DNS_RESOLVER_RECURSIVE_H

#include <string>
#include <vector>
#include <map>
#include <cstdint>

namespace dns_resolver {
    static const std::vector<std::string> ROOT_NAMESERVERS = {
        "198.41.0.4",           // a.root-servers.net
        "199.9.14.201",         // b.root-servers.net
        "192.33.4.12",          // c.root-servers.net
        "199.7.91.13",          // d.root-servers.net
        "192.203.230.10",       // e.root-servers.net
        "198.97.190.53",        // f.root-servers.net
        "192.112.36.4",         // g.root-servers.net
        "198.19.249.2"          // i.root-servers.net
    };

    enum class ResponseCode : uint8_t {
        NoError = 0,
        FormatError = 1,
        ServerFailure = 2,
        NoDomain = 3,
        NotImplemented = 4,
        QueryRefused = 5,
        Timout = 6
    };

    struct ResolutionResult {
        bool successful;
        std::vector<std::string> addresses;
        ResponseCode responseCode;
        int  queryCount;
        std::string errorMessage;
    };

    class RecursiveResolver {
        public:
            RecursiveResolver();
            ~RecursiveResolver();

            ResolutionResult resolveRecursive(const std::string& domain, uint16_t queryType = 1);

            ResolutionResult queryServer(const std::string& domain,
                                          const std::string& server,
                                        uint16_t queryType = 1);

            std::vector<std::string> getNameServers(const std::string& domain,
                                                    const std::string& server);
                                                
            static std::string extractDomain(const std::string& fqdn);

            void setMaxQueries(int maxQueries);

            void setQueryTimeout(int timeoutMs);

        private:
                int maxQueries;
                int queryTimeout;


                ResolutionResult recursiveLookup(const std::string& domain,
                                                uint16_t queryType,
                                                const std::string& server,
                                                int currentHop
                                            );

                std::vector<std::string> parseNameserverResponse(const std::string& response);

                static std::string responseCodeToString(ResponseCode code);
    };
}


#endif