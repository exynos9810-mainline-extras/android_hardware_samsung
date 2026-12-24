/*
 * SPDX-FileCopyrightText: 2025 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#include <glob.h>
#include <fstream>
#include <string>

#include "GloveMode.h"

namespace aidl {
namespace vendor {
namespace lineage {
namespace touch {

// The mainline sec_ts driver has no command interface, only a boolean attribute
static std::string gloveModeNode() {
    std::string node;
    glob_t found;

    if (glob(TSP_GLOVE_MODE_NODE, 0, nullptr, &found) == 0) node = found.gl_pathv[0];
    globfree(&found);
    return node;
}

bool GloveMode::isSupported() {
    if (!gloveModeNode().empty()) return true;

    std::ifstream file(TSP_CMD_LIST_NODE);
    if (file.is_open()) {
        std::string line;
        while (getline(file, line)) {
            if (!line.compare("glove_mode")) return true;
        }
        file.close();
    }
    return false;
}

ndk::ScopedAStatus GloveMode::getEnabled(bool* _aidl_return) {
    if (const std::string node = gloveModeNode(); !node.empty()) {
        std::ifstream attribute(node);
        std::string value;
        *_aidl_return = getline(attribute, value) && value == "1";
        return ndk::ScopedAStatus::ok();
    }

    std::ifstream file(TSP_CMD_RESULT_NODE);
    if (file.is_open()) {
        std::string line;
        getline(file, line);
        *_aidl_return = !line.compare("glove_mode,1:OK");
        file.close();
    }

    return ndk::ScopedAStatus::ok();
}

ndk::ScopedAStatus GloveMode::setEnabled(bool enabled) {
    if (const std::string node = gloveModeNode(); !node.empty()) {
        std::ofstream attribute(node);
        attribute << (enabled ? "1" : "0") << std::flush;
        if (!attribute) return ndk::ScopedAStatus::fromExceptionCode(EX_ILLEGAL_STATE);
        return ndk::ScopedAStatus::ok();
    }

    std::ofstream file(TSP_CMD_NODE);
    file << "glove_mode," << (enabled ? "1" : "0");

    return ndk::ScopedAStatus::ok();
}

}  // namespace touch
}  // namespace lineage
}  // namespace vendor
}  // namespace aidl
