include_guard()

define_property(GLOBAL PROPERTY ALL_SOURCES)

macro(add_source SOURCE_FILE)
    set(TARGET "${CMAKE_CURRENT_SOURCE_DIR}/${SOURCE_FILE}")
    set_property(GLOBAL APPEND PROPERTY GLOBAL_SOURCES "${TARGET}")
endmacro()

