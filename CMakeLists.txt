cmake_minimum_required(VERSION 3.14)
project(smart-links VERSION 1.0.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(core STATIC
    core/core.cpp
    core/context.h core/predicate.h core/action.h core/rule.h
    core/engine.h core/engine.cpp
    core/fallback.h
)
target_include_directories(core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
add_library(loader STATIC plugins/loader.cpp)
target_link_libraries(loader PRIVATE core)
# rule-admin — копипаст linkd: тот же listen, другой handler. SQLite, не pqxx.
# httplib — через include-путь third_party (как у linkd), НЕ httplib::httplib (таргета нет).
add_executable(rule-admin services/rule-admin/rule_admin.cpp)
target_include_directories(rule-admin PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/third_party)
target_link_libraries(rule-admin PRIVATE sqlite3)
target_include_directories(loader PRIVATE ${CMAKE_SOURCE_DIR}/core)
add_library(time_rule SHARED plugins/time_rule_plugin.cpp)
target_link_libraries(time_rule PRIVATE core)

add_library(predicates INTERFACE)
target_include_directories(predicates INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(predicates INTERFACE core)

add_executable(linkd services/linkd/linkd.cpp)
target_include_directories(linkd PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/third_party)
target_link_libraries(linkd PRIVATE core predicates)

add_library(proto_objs OBJECT proto/geo.pb.cc proto/geo.grpc.pb.cc)
target_include_directories(proto_objs PUBLIC ${CMAKE_SOURCE_DIR})

find_library(ABSL_SYNC_LIB       absl_synchronization   REQUIRED)
find_library(ABSL_STR_LIB        absl_strings           REQUIRED)
find_library(ABSL_STATUS_LIB     absl_status            REQUIRED)
find_library(GPR_LIB             gpr                    REQUIRED)
find_library(UPB_LIB             upb                    REQUIRED)
find_library(ADDRESS_SORTING_LIB address_sorting        REQUIRED)
find_library(CARES_LIB           cares                  REQUIRED)
find_library(PROTOBUF_LIB        protobuf               REQUIRED)

add_executable(geo-resolver services/geo-resolver/geo_resolver.cpp)
target_link_libraries(geo-resolver PRIVATE
    proto_objs
    grpc++
    grpc
    ${GPR_LIB}
    ${UPB_LIB}
    ${ADDRESS_SORTING_LIB}
    ${CARES_LIB}
    ${ABSL_SYNC_LIB}
    ${ABSL_STR_LIB}
    ${ABSL_STATUS_LIB}
    ${PROTOBUF_LIB}
)

find_package(Catch2 3 QUIET)
if(Catch2_FOUND)
    add_executable(tests
        tests/test_step1.cpp
        tests/engine_test.cpp
        tests/middleware_test.cpp
        tests/container_test.cpp
        tests/time_window_test.cpp
        tests/composite_test.cpp
        tests/geo_zone_test.cpp
        tests/plugin_test.cpp
    )
    target_include_directories(tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    target_compile_definitions(tests PRIVATE
        BUILD_DIR="${CMAKE_BINARY_DIR}"
    )
    target_link_libraries(tests PRIVATE core predicates loader Catch2::Catch2WithMain)
    enable_testing()
    add_test(NAME step1 COMMAND tests)
else()
    message(WARNING "Catch2 не найден — тесты не собираются. Шаг 1 не закрыт.")
endif()
set(CPACK_GENERATOR "DEB")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "you@example.com")
include(CPack)
