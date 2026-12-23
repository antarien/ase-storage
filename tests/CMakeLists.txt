#[[
ASE TEST CONFIGURATION

@file        tests/CMakeLists.txt
@brief       Test configuration for ase-storage
@description Unit tests with doctest framework (workflow transition engine).

@module      ase-storage
@layer       3 (Module)
@created     2026-07-11
@modified    2026-07-11
@version     00.00.39.00040 [core]

Copyright (c) Jan Ohlmann. All rights reserved.
Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
SPDX-License-Identifier: LicenseRef-ASE-LIC

CMAKE TEST COMPLIANCE

[ ] add_executable() with explicit test file list
[ ] NO file(GLOB ...) for test files!
[ ] target_link_libraries() with module and doctest::doctest
[ ] set_target_properties() with RUNTIME_OUTPUT_DIRECTORY
[ ] add_test() for CTest integration
[ ] Test executable name: ${PROJECT_NAME}-test
]]

add_executable(${PROJECT_NAME}-test
    #[[
    TEST FILES
    Unit test source files (explicit, no GLOB).
    ]]
    test_storage_wflw.cpp
    #[[ Backlog #111: the SES_* family a dead session used to leave behind.
        test_storage_wflw.cpp owns DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN for this
        executable — this file must NOT define a second main. ]]
    test_storage_sess_cln.cpp
)

# Der doctest-Einstiegspunkt steht HIER und nicht als `#define` im Kopf von test_storage_wflw.cpp,
# weil MACRO_DEFINITION_FORBIDDEN ihn dort meldet. Die Uebersetzungsdefinition wirkt auf der
# Kommandozeile, also VOR jedem #include — doctest erzeugt weiterhin genau ein main().
#
# UND SIE STEHT AUF DER QUELLE, NICHT AUF DEM ZIEL, weil dieses Ziel ZWEI Quellen hat. Ein
# target_compile_definitions gaebe das Makro BEIDEN Uebersetzungseinheiten — zwei main(), Bruch
# am Linker. Genau davor warnt der Kommentar oben an test_storage_sess_cln.cpp seit Backlog #111;
# set_source_files_properties haelt dieselbe Zusage, nur an der Stelle, wo der Validator sie
# nicht als Makrodefinition im Quelltext sieht.
#
# GEZAEHLT WERDEN DIE QUELLEN DES ZIELS, NIE DIE DATEIEN IM VERZEICHNIS: die einquellige Form
# steht in den anderen Testverzeichnissen dieses Baums und waere hier ein Linkerfehler.
set_source_files_properties(test_storage_wflw.cpp PROPERTIES
    COMPILE_DEFINITIONS DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
)

target_link_libraries(${PROJECT_NAME}-test
    PRIVATE
        ase::storage
        doctest::doctest
)

set_target_properties(${PROJECT_NAME}-test PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

add_test(NAME ${PROJECT_NAME}-test COMMAND ${PROJECT_NAME}-test)

#[[
STANDARD MODULE TEST (register B1429, ARCH_ASE_MOD_TESTS)
@usecase     usecase:100265 - check access clearance
@actor       Provider Credential Keeper (PROVCREKEE)
The generic CLI simulation of ase::tests::run with the ONE adapter ModuleTestAdapter: it composes
StorageModule alone, resolves the tags from codegen.json and judges data/rts/verification.json.
Exit code 1 when a rule is violated. A problem a player saw is added to verification.json as a rule.
The RTS directory is baked in absolute: `ase tests` starts the binary directly, with no flag.
]]
add_executable(${PROJECT_NAME}-standard-test test_storage_standard.cpp)
target_link_libraries(${PROJECT_NAME}-standard-test PRIVATE
    ase::storage
    ase::hub
    ase::tests
)
target_compile_definitions(${PROJECT_NAME}-standard-test
    PRIVATE ASE_MODULE_TEST_RTS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/../data/rts"
)
set_target_properties(${PROJECT_NAME}-standard-test PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)
add_test(NAME ${PROJECT_NAME}-standard-test
    COMMAND ${PROJECT_NAME}-standard-test --rts ${CMAKE_CURRENT_SOURCE_DIR}/../data/rts
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)
#[[
THE ACCEPTANCE TEST (usecase:101396 assure engine component quality). ase-storage-acceptance-test reads every
criterion of modules/ase-storage/acceptance/ and hands the scenario it names to judge_unit of the acceptance kernel
(manager_space_full: StorageIniSystem started over a registry filled to its entity mask but for the criterion's live
room). The folder of the criteria reaches it as a compile definition. The runtime follows the profile, named target
by target: a CMake variable in the link list is refused by the headless check of the acceptance programs.
]]
add_executable(ase-storage-acceptance-test test_storage_acceptance.cpp)
target_compile_definitions(ase-storage-acceptance-test PRIVATE
    DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
    ASE_STORAGE_ACCEPTANCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/../acceptance"
    ASE_ACCEPTANCE_BUILD="${CMAKE_BINARY_DIR}"
)
target_link_libraries(ase-storage-acceptance-test
    PRIVATE
        ase::storage
        ase::tests-acceptance
        doctest::doctest
)
if(ASE_RUNTIME_PROFILE STREQUAL "embedded")
    target_link_libraries(ase-storage-acceptance-test PRIVATE ase::kernel-embedded)
else()
    target_link_libraries(ase-storage-acceptance-test PRIVATE ase::ecs)
endif()
set_target_properties(ase-storage-acceptance-test PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
# THE UNIT HOOK RUNS THIS PROGRAM, NEVER CTEST: tools/ase-forge/ase-harness/lib/unit_acceptance.py builds this target
# alone after a write into its unit or its closure and runs it within ASE_ACCEPTANCE_DEADLINE_S (ARCH_ASE_AUT).
set_target_properties(ase-storage-acceptance-test PROPERTIES EXCLUDE_FROM_ALL ON ASE_ACCEPTANCE_DEADLINE_S 300)
