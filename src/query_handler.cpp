#include "dns_resolver/query_handler.h"
#include <Poco/Net/DatagramSocket.h>
#include <Poco/Net/SocketAddress.h>
#include <Poco/Net/IPAddress.h>
#include <Poco/Exception.h>
#include <iostream>
#include <sstream>
#include <cstring>
#include <Poco/Net/HostEntry.h>
#include <Poco/Net/DNS.h>

using namespace Poco::Net;

namespace dns_resolver {

    #pragma pack(push, 1)
    struct DNSHeader {
        uint16_t id;
        uint16_t flags;
        uint16_t qdcount;
        uint16_t ancount;
        uint16_t nscount;  //Number of authority records
        uint16_t arcount;  //Number of additional records
    };

    #pragma pack(pop)

    QueryHandler::QueryHandler() {
    }

    QueryHandler::~QueryHandler(){

    }


    std::string QueryHandler::domainNameToWireFormat(const std::string& domain) {
        std::string result;
        std::string label;

        for(size_t i = 0; i < domain.length(); i++){
            if(domain[i] == '.'){
                if(!label.empty()){
                    result += static_cast<char>(label.length());
                    result += label;
                    label.clear();
                }
            } else {
                label += domain[i];
            }
        }

        if(!label.empty()){
            result += static_cast<char>(label.length());
            result+= label;
        }

        result += '\0';
        return result;
    }

    std::vector<std::string> QueryHandler::queryDNS(const std::string& domain, const std::string& dnsServer) {
        try{
            std::vector<std::string> results;

            Poco::Net::HostEntry entry = Poco::Net::DNS::hostByName(domain);

            for(const auto& addr : entry.addresses()){
                if(addr.family() == IPAddress::IPv4){
                    results.push_back(addr.toString());
                }
            }

            return results;
        } catch (const Poco::Exception& ex){
            std::cerr << "DNS A Query Error: " << ex.displayText() << std::endl;
            return {};
        }
    }

    std::vector<std::string> QueryHandler::queryA(const std::string&domain, const std::string& dnsServer){
        try{
            std::vector<std::string> results;
            Poco::Net::HostEntry entry = Poco::Net::DNS::hostByName(domain);
            
            for(const auto& addr: entry.addresses()){
                if(addr.family() == IPAddress::IPv4) {
                    results.push_back(addr.toString());
                }
            }

            return results;
        } catch (const Poco::Exception& ex){
            std::cerr << "DNS A Query Error: " << ex.displayText() << std::endl;
            return {};
        }
    }

    std::vector<std::string> QueryHandler::queryAAAA(const std::string& domain, const std::string& dnsServer){
        try{
            std::vector<std::string> results;
            Poco::Net::HostEntry entry = Poco::Net::DNS::hostByName(domain);

            for(const auto& addr : entry.addresses()){
                if(addr.family() == IPAddress::IPv6){
                    results.push_back(addr.toString());
                }
            }

            return results;
        } catch (const Poco::Exception& ex){
            std::cerr << "DNS AAAA Query Error: " << ex.displayText() << std::endl;
            return {};
        }
    }

    std::vector<DNSRecord> QueryHandler::parseResponse(const std::vector<uint8_t>& response){
        std::vector<DNSRecord> records;
        return records;
    }

    std::vector<std::string> QueryHandler::extractIPAddresses(const std::vector<DNSRecord>& records){
        std::vector<std::string> ips;
        for(const auto& record: records){
            ips.push_back(record.data);
        }
        return ips;
    }
}