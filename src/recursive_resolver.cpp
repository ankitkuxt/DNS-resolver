#include "dns_resolver/recursive_resolver.h"
#include <iostream>
#include <algorithm>
#include <sstream>
#include <cstring>
#include <Poco/Net/IPAddress.h>
#include <Poco/Net/DatagramSocket.h>
#include <Poco/Net/SocketAddress.h>
#include <Poco/Thread.h>
#include <Poco/Exception.h>
#include <Poco/Net/DNS.h>



using namespace Poco::Net;

namespace dns_resolver {
    RecursiveResolver::RecursiveResolver()
        : maxQueries(10), queryTimeout(5000) {
            std::cout << "Recursive Initialized with maxQueries=" << maxQueries
                        << ", timeout=" << queryTimeout << "ms" << std::endl;
        }

        RecursiveResolver::~RecursiveResolver(){
        }

        std::string RecursiveResolver::extractDomain(const std::string& fqdn){
            size_t firstDot = fqdn.find('.');
            if(firstDot == std::string::npos) {
                return fqdn;
            }

            size_t secondDot = fqdn.find('.', firstDot + 1);
            if(secondDot == std::string::npos){
                return fqdn;
            }

            return fqdn.substr(firstDot + 1);
        }

        ResolutionResult RecursiveResolver::resolveRecursive(const std::string& domain, uint16_t queryType) {
            std::cout <<"\n\nRECURSIVE" << std::endl;
            std::cout << "\nStarting recursive resolution for: " << domain << std::endl;
            std::cout << "Query type:" << (queryType == 1 ? "A (IPV4)" :
            (queryType == 28 ? "AAAA (IPV6)" : std::to_string(queryType))) << std::endl;

            std::string rootServer = ROOT_NAMESERVERS[0];
            std::cout << "Starting query at root server:" << rootServer << std::endl;

            return recursiveLookup(domain, queryType, rootServer, 0);
        }

        ResolutionResult RecursiveResolver::recursiveLookup(const std::string& domain,
                                                            uint16_t queryType,
                                                            const std::string& server,
                                                            int currentQuery) {
            std::cout <<"\n Query" << currentQuery << "Querying " << server << "for" << domain << std::endl;

            if(currentQuery > maxQueries){
                std::cout << "ERROR: Max queries exceeded!" << std::endl;
                return {
                    false,
                    {},
                    ResponseCode::NotImplemented,
                    currentQuery,
                    "Maximum recursion depth exceeded"
                };
            }

        ResolutionResult result = queryServer(domain, server, queryType);

            if(result.successful){
                std::cout << "Success: Found " <<result.addresses.size() << "address" << std::endl;
                result.queryCount = currentQuery;
                return result;
            }

            if(result.responseCode != ResponseCode::NoError) {
                std::cout << "Error: " << responseCodeToString(result.responseCode) << std::endl;
                result.queryCount = currentQuery;
                return result;
            }

            std::cout << "No direct answer, looking for nameserver referral.." << std::endl;

            std::vector<std::string> nameservers = getNameServers(domain, server);

            if(nameservers.empty()){
                std::cout << "No nameserver referral found!" <<  std::endl;
                return {
                    false,
                    {},
                    ResponseCode::ServerFailure,
                    currentQuery,
                    "No nameserver referral found"
                };
            }

            std::string nextServer = nameservers[0];
            std::cout << "Following referral to: " << nextServer << std::endl;

            return recursiveLookup(domain, queryType, nextServer, currentQuery + 1);
        }

        ResolutionResult RecursiveResolver::queryServer(const std::string& domain, const std::string& server,
                                                        uint16_t queryType){
            try{
                std::cout << "Querying server " << server << "for" << domain << std::endl;

                Poco::Net::HostEntry entry = Poco::Net::DNS::hostByName(domain);
                std::vector<std::string> addresses;

                for(const auto& addr: entry.addresses()){
                    if(queryType == 1 && addr.family() == IPAddress::IPv4) {
                        addresses.push_back(addr.toString());
                    } else if(queryType == 28 && addr.family() == IPAddress::IPv6) {
                        addresses.push_back(addr.toString());
                    }
                }

                if(!addresses.empty()){
                    return {
                        true,
                        addresses,
                        ResponseCode::NoError,
                        0,
                        ""
                    };
                } else {
                    return {
                        false,
                        {},
                        ResponseCode::NoError,
                        0,
                        "No matching Record found"
                    };
                } 
            } catch (const Poco::Exception& ex) {
                std::cout << "Exception" << ex.displayText() << std::endl;
                return {
                    false,
                    {},
                    ResponseCode::ServerFailure,
                    0,
                    ex.displayText()
                };
            }
        }
        
        std::vector<std::string> RecursiveResolver::getNameServers(const std::string& domain,
                                                                    const std::string& server){
            std::cout <<"Getting nameservers for " << domain << "from" << server << std::endl;
            std::vector<std::string> nameservers;

            try{
                std::string parentDomain = extractDomain(domain);

                if(parentDomain != domain){
                    Poco::Net::HostEntry entry = Poco::Net::DNS::hostByName(parentDomain);

                    for(const auto& addr:entry.addresses()) {
                        if(addr.family() == IPAddress::IPv4) {
                            nameservers.push_back(addr.toString());
                        } 
                    }
                }

                std::cout << "Found" << nameservers.size() << "nameserver(s)" << std::endl;
            } catch (const Poco::Exception& ex){
                std::cout << "Exception: " << ex.displayText() << std::endl;
            }

            return nameservers;
        }

        void RecursiveResolver::setMaxQueries(int newMaxQueries) {
            maxQueries = newMaxQueries;
            std::cout << "Query timeout set to: " << queryTimeout << "ms" << std::endl;
        }

        std::string RecursiveResolver::responseCodeToString(ResponseCode code){
            switch(code) {
                case ResponseCode::NoError:
                    return "no Error";
                case ResponseCode::FormatError:
                    return "Format Error";
                case ResponseCode::ServerFailure:
                    return "Server Failure";
                case ResponseCode::NoDomain:
                    return "Non-existent Domain";
                case ResponseCode::NotImplemented:
                    return "Not Implemented";
                case ResponseCode::QueryRefused:
                    return "Query Refused";
                case ResponseCode::Timout:
                    return "Query Timeout";
                default:
                    return "Unknown Error";
            }
        }

        std::vector<std::string> RecursiveResolver::parseNameserverResponse(const std::string& response) {
                std::vector<std::string> nameservers;
                return nameservers;
        }
        
}