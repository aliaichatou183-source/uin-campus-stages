# ---------------------------------------------------------------
# Module Stages et soutenances (sujet 8)
# Dépend du noyau UIN-Campus (uin::core) ; le noyau ne dépend jamais du module.
# ---------------------------------------------------------------

add_library(uincampus_stages
    # commun
    src/commun/date.cpp
    src/commun/validation.cpp
    src/commun/identifiants.cpp
    src/commun/empreinte.cpp
    # Membre 1 : organismes, offres, tuteurs, conventions
    src/organismes/organisme.cpp
    src/organismes/offre_stage.cpp
    src/organismes/tuteur.cpp
    src/organismes/convention_stage.cpp
    # Membre 2 : suivi des stages et jurys
    src/suivi/etat_stage.cpp
    src/suivi/stage.cpp
    src/suivi/jury.cpp
    # Membre 3 : soutenances et planification
    src/soutenances/salle.cpp
    src/soutenances/soutenance.cpp
    src/soutenances/planificateur_soutenances.cpp
    # Intégration : services
    src/services/gestion_stages.cpp
    src/services/persistance_csv.cpp
)

add_library(uin::stages ALIAS uincampus_stages)

target_include_directories(uincampus_stages
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(uincampus_stages
    PUBLIC
        uin::core
    PRIVATE
        uincampus_options
)

target_compile_features(uincampus_stages PUBLIC cxx_std_23)

# Application console
add_executable(uin-stages app/main.cpp app/demo.cpp)
target_link_libraries(uin-stages PRIVATE uincampus_stages uincampus_options)

install(TARGETS uin-stages RUNTIME DESTINATION bin)

# ---------------------------------------------------------------
# Tests (sans bibliothèque externe) : un exécutable par domaine, lancés par CTest.
# Désactivables avec -DUINCAMPUS_STAGES_BUILD_TESTS=OFF.
# ---------------------------------------------------------------

option(UINCAMPUS_STAGES_BUILD_TESTS "Construire les tests du module Stages" ON)

if(UINCAMPUS_STAGES_BUILD_TESTS)
    foreach(nom IN ITEMS organismes suivi soutenances identifiants persistance)
        add_executable(test_stages_${nom} tests/test_${nom}.cpp)
        target_link_libraries(test_stages_${nom}
            PRIVATE
                uincampus_stages
                uincampus_options
        )
        add_test(NAME stages_${nom} COMMAND test_stages_${nom})
    endforeach()

    # Le test de persistance recharge aussi les fichiers de démonstration livrés avec le module.
    target_compile_definitions(test_stages_persistance PRIVATE
        UIN_STAGES_DONNEES_DEMO="${CMAKE_CURRENT_SOURCE_DIR}/donnees/demo")
endif()
