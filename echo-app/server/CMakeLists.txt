set(SERVER_SOURCES
    source/server.cpp
)

add_executable(server
    ${SERVER_SOURCES}
)

configure_demo_target(server)

install(TARGETS server
    RUNTIME DESTINATION "${DEMO_INSTALL_BIN}"
)

