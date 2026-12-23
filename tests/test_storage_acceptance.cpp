/**
 * ASE MODULE ACCEPTANCE TEST - THE START OF ASE-STORAGE, JUDGED BY ITS CRITERIA AS DATA
 *
 * @file        test_storage_acceptance.cpp
 * @design      DSGN_016
 * @brief       Runs every acceptance criterion of ase-storage over the start of its manager at a full live room
 * @description The acceptance criteria of ase-storage live as data in modules/ase-storage/acceptance/, one file
 *              each (shared/ase-tests/include/ase/tests/acceptance_criterion.hpp names the form). This program holds
 *              no criterion of its own; it holds the scenarios a criterion can name and hands them to judge_unit of
 *              the acceptance kernel: the criterion as written must hold, its counter probe must break it, and every
 *              parameter set RapidCheck draws from its ranges must hold as well.
 *
 *              THE SCENARIO manager_space_full fills a registry to its entity mask but for the criterion's live_room
 *              places, starts StorageIniSystem, runs its passes and records the entities they created; the stop runs
 *              after the count. A create at the mask aborts in entity_at, and the verdict written red before the run
 *              stays red.
 *
 * @module      ase-storage
 * @layer       3 (Module)
 * @category    process/validation/check
 * @usecase     usecase:101396 - assure engine component quality
 * @actor       Engine Unit Test (ENGUTEST)
 * @created     2026-12-08
 * @modified    2026-12-08
 * @version     00.00.01.00001 [seed]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 */

#include <doctest/doctest.h>

#include <ase/storage/systems/keycard/storage_ini_sys.hpp>

#include <ase/tests/acceptance_criterion.hpp>
#include <ase/tests/acceptance_measure.hpp>
#include <ase/tests/acceptance_property.hpp>

#include <string>

namespace acc = ase::tests::acceptance;

namespace {

/** The scenario a criterion names, or an empty one: judge_unit reports a name this program does not hold. */
acc::Scenario scenario_named(const std::string& name) {
    if (name == "manager_space_full") {
        return acc::started_at_full_space<ase::ecs::Registry, ase::storage::StorageIniSystem>;
    }
    return {};
}

}  // namespace

TEST_CASE("usecase:101396: every acceptance criterion of ase-storage holds as written") {
    const acc::UnitRun run =
        acc::judge_unit(ASE_STORAGE_ACCEPTANCE_DIR, "ase-storage", ASE_ACCEPTANCE_BUILD, __FILE__, scenario_named);
    for (const std::string& line : run.lines) {
        MESSAGE(line);
    }
    for (const std::string& failure : run.failures) {
        FAIL_CHECK(failure);
    }
    CHECK(run.failures.empty());
}
