# Keep assertions active in optimized builds because they execute test calls.
if(MSVC)
    add_compile_options(/UNDEBUG)
else()
    add_compile_options(-UNDEBUG)
endif()

add_executable(ratos_dns_tests dns/dns_tests.c)
target_include_directories(ratos_dns_tests PRIVATE ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(ratos_dns_tests PRIVATE ratatoskr_static)
add_test(NAME ratos_dns_tests COMMAND ratos_dns_tests)

add_executable(ratos_dns_g7_native_verification_tests dns/dns_g7_native_verification_tests.c)
target_include_directories(ratos_dns_g7_native_verification_tests PRIVATE ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(ratos_dns_g7_native_verification_tests PRIVATE ratatoskr_static)
add_test(NAME ratos_dns_g7_native_verification_tests COMMAND ratos_dns_g7_native_verification_tests)

if(UNIX)
    add_executable(ratos_dns_g7_configured_limits_rereview_tests
        dns/dns_g7_configured_limits_rereview_tests.c)
    target_include_directories(ratos_dns_g7_configured_limits_rereview_tests PRIVATE ${PROJECT_SOURCE_DIR}/src)
    target_link_libraries(ratos_dns_g7_configured_limits_rereview_tests PRIVATE ratatoskr_static)
    add_test(NAME ratos_dns_g7_configured_limits_rereview_tests
        COMMAND ratos_dns_g7_configured_limits_rereview_tests)
    set_tests_properties(ratos_dns_g7_configured_limits_rereview_tests PROPERTIES TIMEOUT 10)
endif()

add_executable(ratos_abi_tests core/abi_tests.c)
target_link_libraries(ratos_abi_tests PRIVATE ratatoskr_static)
add_test(NAME ratos_abi_tests COMMAND ratos_abi_tests)

if(RATOS_BUILD_CLI)
    add_test(NAME ratos_cli_help COMMAND ratos --help)
    find_package(Python3 COMPONENTS Interpreter QUIET)
    if(Python3_Interpreter_FOUND)
        add_test(NAME ratos_dns_udp_tcp_integration
            COMMAND ${Python3_EXECUTABLE}
                ${CMAKE_CURRENT_SOURCE_DIR}/integration/dns_fixture_test.py
                $<TARGET_FILE:ratos>)
    endif()
endif()

add_executable(ratos_dns_caller_driven_tests dns/dns_caller_driven_tests.c)
target_link_libraries(ratos_dns_caller_driven_tests PRIVATE ratatoskr_static)
add_test(NAME ratos_dns_caller_driven_tests COMMAND ratos_dns_caller_driven_tests)
set_tests_properties(ratos_dns_caller_driven_tests PROPERTIES TIMEOUT 10)
