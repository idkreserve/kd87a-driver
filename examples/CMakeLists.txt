set(EXAMPLES
    set_key_static_color
    set_static_color
    mockdev
)

foreach(example ${EXAMPLES})
    add_executable(${example} ${example}.c)
    target_link_libraries(${example} PRIVATE kd87a)
endforeach()
