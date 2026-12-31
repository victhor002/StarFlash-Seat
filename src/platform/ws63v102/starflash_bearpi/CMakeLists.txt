set(SOURCES ${SOURCES} "${CMAKE_CURRENT_SOURCE_DIR}/bearpi_boot.c" PARENT_SCOPE)

if(TARGET ws63-liteos-app)
    target_link_options(ws63-liteos-app PRIVATE "-Wl,-T${CMAKE_CURRENT_SOURCE_DIR}/bearpi_boot.ld")
endif()
