#pragma once
#include <Poco/Exception.h>

POCO_DECLARE_EXCEPTION(, DNSException, Poco::Exception)
POCO_DECLARE_EXCEPTION(, DNSCacheException, DNSException)
POCO_DECLARE_EXCEPTION(, DNSResolverException, DNSException)