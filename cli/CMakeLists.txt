add_executable(ratos
    main.c
    commands/dns.c
    commands/registry.c)

ratos_configure_executable(ratos)
target_include_directories(ratos PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(ratos PRIVATE ${RATOS_LINK_TARGET})

if(UNIX AND RATOS_BUILD_SHARED)
    # Resolve the shared library in the installed prefix, including user-local installs.
    if(IS_ABSOLUTE "${CMAKE_INSTALL_LIBDIR}")
        set(ratos_install_rpath "${CMAKE_INSTALL_LIBDIR}")
    else()
        file(RELATIVE_PATH ratos_installed_libdir
            "${CMAKE_INSTALL_FULL_BINDIR}" "${CMAKE_INSTALL_FULL_LIBDIR}")
        if(APPLE)
            set(ratos_install_rpath "@loader_path/${ratos_installed_libdir}")
        else()
            set(ratos_install_rpath "$ORIGIN/${ratos_installed_libdir}")
        endif()
    endif()
    set_property(TARGET ratos APPEND PROPERTY INSTALL_RPATH "${ratos_install_rpath}")
endif()
