# Application principale

add_executable(uin-campus main.cpp)

target_link_libraries(uin-campus
    PRIVATE
        uin::core
        uin::parc
        uincampus_options
)

install(TARGETS uin-campus RUNTIME DESTINATION bin)

# Tests

if(BUILD_TESTING)

    add_executable(test-parc-informatique test_parc_informatique.cpp)

    target_link_libraries(test-parc-informatique
        PRIVATE uin::core uin::parc uincampus_options
    )

    add_test(NAME test-parc-informatique COMMAND test-parc-informatique)

    add_executable(test-laboratoire test_laboratoire.cpp)

    target_link_libraries(test-laboratoire
        PRIVATE uin::core uincampus_options
    )

    add_test(NAME test-laboratoire COMMAND test-laboratoire)

    add_executable(test-incidents test_incidents.cpp)

    target_link_libraries(test-incidents
        PRIVATE uin::core uin::parc uincampus_options
    )

    add_test(NAME test-incidents COMMAND test-incidents)

endif()
