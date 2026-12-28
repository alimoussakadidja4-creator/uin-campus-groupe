# APPLICATION PRINCIPALE UIN-CAMPUS

add_executable(uin-campus
    main.cpp
)

target_link_libraries(uin-campus
    PRIVATE
        uin::core
        uin::parc
        uincampus_options
)

install(TARGETS uin-campus RUNTIME DESTINATION bin)


# APPLICATION DE GESTION DU PARC INFORMATIQUE

add_executable(uin-campus-parc
    parc_main.cpp
)

target_link_libraries(uin-campus-parc
    PRIVATE
        uin::core
        uin::parc
        uincampus_options
)

install(TARGETS uin-campus-parc RUNTIME DESTINATION bin)


# TESTS AUTOMATISES

if(BUILD_TESTING)

    add_executable(test-parc-informatique
        test_parc_informatique.cpp
    )

    target_link_libraries(test-parc-informatique
        PRIVATE
            uin::core
            uin::parc
            uincampus_options
    )

    add_test(NAME test-parc-informatique
        COMMAND test-parc-informatique
    )

    add_executable(test-laboratoire
        test_laboratoire.cpp
    )

    target_link_libraries(test-laboratoire
        PRIVATE
            uin::core
            uincampus_options
    )

    add_test(NAME test-laboratoire
        COMMAND test-laboratoire
    )

    add_executable(test-incidents
        test_incidents.cpp
    )

    target_link_libraries(test-incidents
        PRIVATE
            uin::core
            uin::parc
            uincampus_options
    )

    add_test(NAME test-incidents
        COMMAND test-incidents
    )
    add_executable(test-depot-csv test_depot_csv.cpp)

    target_link_libraries(test-depot-csv
        PRIVATE uin::core uin::parc uincampus_options
    )

    add_test(
        NAME test-depot-csv
        COMMAND test-depot-csv
    )

add_executable(test-reservations-csv test_reservations_csv.cpp)

    target_link_libraries(test-reservations-csv
        PRIVATE uin::core uin::parc uincampus_options
    )

    add_test(
        NAME test-reservations-csv
        COMMAND test-reservations-csv
    )

    add_executable(test-incidents-csv
        test_incidents_csv.cpp
    )

    target_link_libraries(test-incidents-csv
        PRIVATE
            uin::core
            uin::parc
            uincampus_options
    )

    add_test(
        NAME test-incidents-csv
        COMMAND test-incidents-csv
    )
endif()
