// Copyright (c) 2026 Chengdu NavBot Technology Co., Ltd.
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <string>
// MSVC iterator debugging changes the container ABI used by the prebuilt DDS libraries.
#if defined(_MSC_VER) && defined(_ITERATOR_DEBUG_LEVEL) && _ITERATOR_DEBUG_LEVEL != 0
#error "Kinatric SDK prebuilt DDS uses Release C++ ABI: select Release or RelWithDebInfo (/MD)"
#endif
namespace kinatric {
// SDK release version, independent of the robot service API versions.
inline constexpr const char *kSdkVersion = "2.3.0";
inline constexpr const char *kCompany = "Chengdu NavBot Technology Co., Ltd.";
} // namespace kinatric
