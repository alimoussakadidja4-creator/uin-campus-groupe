file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/generated/uincampus")

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/config.hpp.in"
    "${CMAKE_CURRENT_BINARY_DIR}/generated/uincampus/config.hpp"
    @ONLY
)

# SOCLE UIN-CAMPUS

add_library(uincampus_core
    version.cpp
    regles.cpp
    saisie.cpp
    calculs.cpp
    note.cpp
    ue.cpp
    etudiant.cpp
    matricule.cpp
    promotion.cpp
    personne.cpp
    enseignant.cpp
    administratif.cpp
    evaluation.cpp
)

add_library(uin::core ALIAS uincampus_core)

target_include_directories(uincampus_core
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_BINARY_DIR}/generated
)

target_compile_features(uincampus_core PUBLIC cxx_std_23)

target_link_libraries(uincampus_core
    PUBLIC uincampus_options
)
