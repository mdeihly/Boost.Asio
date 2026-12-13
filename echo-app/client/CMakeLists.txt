set(CLIENT_SOURCES
    source/client.cpp
)

add_executable(client
    ${CLIENT_SOURCES}
)

configure_demo_target(client)

install(TARGETS client
    RUNTIME DESTINATION "${DEMO_INSTALL_BIN}"
)

