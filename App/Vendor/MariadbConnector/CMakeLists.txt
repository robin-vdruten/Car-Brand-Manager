
set(MARIADB_CONNECTOR_ROOT "${CMAKE_CURRENT_SOURCE_DIR}")

set(MARIADB_LIB "${MARIADB_CONNECTOR_ROOT}/mariadbcpp.lib")

if(NOT EXISTS "${MARIADB_LIB}")
    message(FATAL_ERROR "MariaDB library not found at ${MARIADB_LIB}")
endif()

add_library(MariaDbConnector STATIC IMPORTED GLOBAL)

set_target_properties(MariaDbConnector PROPERTIES
    IMPORTED_LOCATION "${MARIADB_LIB}"
    IMPORTED_LOCATION_DEBUG "${MARIADB_LIB}"
    IMPORTED_LOCATION_RELEASE "${MARIADB_LIB}"
    IMPORTED_LOCATION_RELWITHDEBINFO "${MARIADB_LIB}"
    IMPORTED_LOCATION_MINSIZEREL "${MARIADB_LIB}"
    INTERFACE_INCLUDE_DIRECTORIES "${MARIADB_CONNECTOR_ROOT}/include"
)


add_library(MariadbConnector ALIAS MariaDbConnector)

if(WIN32)
    target_compile_definitions(MariaDbConnector INTERFACE NOMINMAX)
endif()

set_target_properties(MariaDbConnector PROPERTIES FOLDER "VendorApp")

message(STATUS "Configured MariaDbConnector (lib=${MARIADB_LIB})")