if("$ENV{SF_FSR_SLE}" STREQUAL "1")
    # The SDK creates the samples target in the parent directory.
    set(server "${CMAKE_CURRENT_SOURCE_DIR}/server.c")
    set_property(SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/bearpi_fsr.c" "${server}"
        DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/.." APPEND PROPERTY COMPILE_DEFINITIONS SF_FSR_SLE)
    list(APPEND SOURCES "${server}" "${CMAKE_CURRENT_SOURCE_DIR}/link.c" "${CMAKE_CURRENT_SOURCE_DIR}/frame.c")
endif()

set(SOURCES ${SOURCES}
    "${CMAKE_CURRENT_SOURCE_DIR}/bearpi_fsr.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/sf_fsr_load.c"
    PARENT_SCOPE)
