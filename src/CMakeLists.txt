set(SOURCES
    main.cpp
    routes.cpp
    store.cpp
    time_utils.cpp
)

add_executable(server ${SOURCES})

target_link_libraries(server PRIVATE nlohmann_json Threads::Threads httplib)
