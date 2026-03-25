#
# App
#

file(GLOB_RECURSE SOURCES
    Source/*.h
    Source/*.cpp
    Vendor/json/*.hpp
    Vendor/flecs/*.c
    Vendor/flecs/*.h
)

include(Vendor/Vendor.cmake)

add_executable(App)

target_sources(App PRIVATE ${SOURCES})

# Match VS filters to directory structure on disk
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${SOURCES})

add_compile_definitions(
    GLFW_INCLUDE_NONE
)

target_link_libraries(App Core MariaDbConnector)

target_include_directories(App PRIVATE Source Vendor)

if(WIN32)
    set(MARIADB_DLL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/Vendor/MariaDbConnector/mariadbcpp.dll")
    if(EXISTS "${MARIADB_DLL_PATH}")
        message(STATUS "Will copy MariaDB DLL: ${MARIADB_DLL_PATH} -> $<TARGET_FILE_DIR:App>")
        add_custom_command(TARGET App POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${MARIADB_DLL_PATH}"
                $<TARGET_FILE_DIR:App>
            COMMENT "Copying mariadbcpp.dll to runtime directory"
        )
    endif()
endif()

set_target_properties(App PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}/App"
)