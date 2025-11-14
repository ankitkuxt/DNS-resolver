# DNS (Domain Name System) - Study Notes

## 1. Introduction to DNS

DNS is a hierarchical, distributed naming system that translates human-readable domain names (e.g., `www.google.com`) into IP addresses (e.g., `142.250.185.46`) that computers use to communicate over the internet.

**Key Purpose:** Enable users to access websites using easy-to-remember domain names instead of numeric IP addresses.

---

## 2. DNS Components

### 2.1 DNS Clients (Resolvers)
- **Definition:** Applications or systems that initiate DNS queries
- **Examples:** Web browsers, email clients, command-line tools (`nslookup`, `dig`)
- **Role:** Send DNS queries to DNS servers to resolve domain names

### 2.2 Recursive Resolvers
- **Definition:** DNS servers that handle queries from clients and perform the complete resolution process
- **Typical:** Internet Service Providers (ISPs) provide recursive resolvers
- **Role:** Query authoritative servers on behalf of clients until they get an answer
- **Caching:** Store results to serve future queries faster

### 2.3 Authoritative DNS Servers
- **Definition:** Servers that hold the actual DNS records for a domain
- **Responsibility:** Maintain and respond with authoritative answers for domains they manage
- **Examples:** Nameservers hosted by domain registrars or hosting providers

### 2.4 Root Nameservers
- **Definition:** The top-level DNS servers in the DNS hierarchy
- **Role:** Direct queries to appropriate Top-Level Domain (TLD) nameservers
- **Count:** 13 root nameservers worldwide (labeled A through M)

### 2.5 TLD Nameservers
- **Definition:** Servers responsible for top-level domains (`.com`, `.org`, `.net`, `.edu`, etc.)
- **Role:** Direct queries to authoritative nameservers for specific domains

---

## 3. DNS Hierarchy

```
Root Nameservers (.)
    ↓
TLD Nameservers (.com, .org, .net, etc.)
    ↓
Authoritative Nameservers (example.com)
    ↓
DNS Records (A, AAAA, CNAME, MX, NS, etc.)
```

---

## 4. DNS Query Types

### 4.1 Recursive Query
- **Client:** "Please resolve `www.example.com` for me completely"
- **Server Responsibility:** Must provide a final answer or an error
- **Process:** Server performs all necessary lookups on behalf of the client
- **Used by:** Client applications querying recursive resolvers

### 4.2 Iterative Query
- **Client:** "What do you know about `www.example.com`?"
- **Server Response:** Either provides the answer or directs to another nameserver
- **Process:** Client follows the referrals and queries each server
- **Used by:** DNS servers querying other DNS servers in the resolution chain

---

## 5. DNS Record Types

| Record Type | Purpose | Example |
|-------------|---------|---------|
| **A** | Maps domain to IPv4 address | `example.com` → `192.0.2.1` |
| **AAAA** | Maps domain to IPv6 address | `example.com` → `2001:db8::1` |
| **CNAME** | Alias for another domain | `www.example.com` → `example.com` |
| **MX** | Mail exchange server | Priority and server for email |
| **NS** | Nameserver for domain | Points to authoritative nameservers |
| **TXT** | Text records | SPF, DKIM, domain verification |
| **SOA** | Start of Authority | Zone metadata |
| **PTR** | Reverse DNS lookup | IP address → domain name |

---

## 6. DNS Resolution Process (Step-by-Step)

### Example: Resolving `www.example.com`

**Step 1:** User enters `www.example.com` in browser
- Browser (DNS client) queries local recursive resolver (usually ISP)

**Step 2:** Recursive resolver queries Root Nameserver
- "Where can I find `.com` TLD nameservers?"
- Root responds with TLD nameserver address

**Step 3:** Recursive resolver queries TLD Nameserver
- "Where can I find `example.com` authoritative nameservers?"
- TLD responds with authoritative nameserver address

**Step 4:** Recursive resolver queries Authoritative Nameserver
- "What is the IP address of `www.example.com`?"
- Authoritative nameserver responds with A record: `192.0.2.1`

**Step 5:** Recursive resolver returns answer to client
- Browser receives IP address and connects to the server

---

## 7. DNS Caching

### Benefits:
- **Reduced Latency:** Cached results served instantly
- **Reduced Load:** Fewer queries to authoritative servers
- **Bandwidth Savings:** Less network traffic

### Cache Levels:
1. **Browser Cache:** Stores recent DNS queries
2. **OS Cache:** Maintains resolved names at operating system level
3. **Recursive Resolver Cache:** ISP DNS servers cache results
4. **TTL (Time-To-Live):** Specifies how long a record can be cached (in seconds)

### Example TTL:
```
example.com A 300 192.0.2.1
```
- This record can be cached for 300 seconds (5 minutes)
- After 300 seconds, the cache entry expires and must be refreshed

---

## 8. DNS Query and Response Packets

### DNS Header Structure:
- **Transaction ID:** Unique identifier for the query/response pair
- **Flags:** Query vs. Response, Recursive Desired, Authoritative Answer, etc.
- **Question Count:** Number of questions in the query
- **Answer Count:** Number of answers in the response
- **Authority Count:** Number of authority records
- **Additional Count:** Number of additional records

### DNS Query Format:
```
Header
Question Section (domain name, query type, query class)
```

### DNS Response Format:
```
Header (with response flag set)
Question Section (echoed from query)
Answer Section (resolved records)
Authority Section (nameserver information)
Additional Section (supplementary information)
```

---

## 9. DNS Message Size

- **Typical Size:** 512 bytes (UDP)
- **Extended:** Up to 4096 bytes with EDNS (Extension Mechanisms for DNS)
- **Protocol:** UDP port 53 (standard), TCP port 53 (for large responses)

---

## 10. Common DNS Tools

| Tool | Purpose | Example |
|------|---------|---------|
| **nslookup** | Query DNS records | `nslookup www.google.com` |
| **dig** | Detailed DNS lookup | `dig www.google.com` |
| **host** | Simple DNS lookup | `host www.google.com` |
| **getent** | Query system databases | `getent hosts www.google.com` |

---

## 11. DNS Security (DNSSEC)

- **Purpose:** Prevent DNS spoofing and cache poisoning attacks
- **Method:** Digital signatures on DNS records
- **Validation:** Clients can verify authenticity of DNS responses

---

## 12. DNS Resolution Failures

### Common Issues:
1. **NXDOMAIN:** Domain name doesn't exist
2. **SERVFAIL:** Server failure (no authoritative answer available)
3. **TIMEOUT:** No response from server
4. **REFUSED:** Server refused to process the query

### Troubleshooting:
- Check DNS server connectivity
- Verify domain name spelling
- Test with different DNS servers (e.g., `8.8.8.8` - Google DNS)
- Check firewall rules and port 53 access

---

## 13. Key Takeaways for DNS Resolver Implementation

1. **Recursive Resolution:** Follow the chain of nameservers to resolve a domain
2. **Caching:** Implement TTL-based caching to improve performance
3. **Error Handling:** Handle timeouts, NXDOMAIN, SERVFAIL, and other errors
4. **DNS Packet Format:** Understand query and response packet structure
5. **Iterative Queries:** Query authoritative servers iteratively to build resolution chain
6. **DNS Record Types:** Support at least A and AAAA records for initial implementation

---

## 14. References for Further Learning

- [RFC 1035 - DNS Protocol](https://tools.ietf.org/html/rfc1035)
- [RFC 3596 - IPv6 DNS Extensions](https://tools.ietf.org/html/rfc3596)
- [DNSSEC Basics](https://www.icann.org/dnssec)
- [How DNS Works - Cloudflare](https://www.cloudflare.com/learning/dns/what-is-dns/)

---

## Study Progress

- [ ] Understand DNS hierarchy and components
- [ ] Learn DNS query types (recursive vs. iterative)
- [ ] Study DNS record types (A, AAAA, CNAME, MX, NS, etc.)
- [ ] Understand DNS resolution process step-by-step
- [ ] Learn about DNS caching and TTL
- [ ] Study DNS packet structure
- [ ] Understand error handling in DNS
- [ ] Review DNS security (DNSSEC basics)
