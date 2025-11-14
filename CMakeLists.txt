cmake_minimum_required(VERSION 3.14)
project(dns_resolver)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${PROJECT_SOURCE_DIR}/include)

include_directories(C:/vcpkg/installed/x64-windows/include)
link_directories(C:/vcpkg/installed/x64-windows/lib)

set(SHARED_SOURCES
    src/dns_resolver.cpp
    src/query_handler.cpp
    src/cache.cpp
    src/recursive_resolver.cpp
)

add_executable(dns_resolver 
    src/main.cpp
    ${SHARED_SOURCES}
)

target_include_directories(dns_resolver PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(dns_resolver PRIVATE PocoNet PocoFoundation)

add_executable(dns_test 
    tests/dns_test.cpp
    ${SHARED_SOURCES}
)

target_include_directories(dns_test PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(dns_test PRIVATE PocoNet PocoFoundation)



