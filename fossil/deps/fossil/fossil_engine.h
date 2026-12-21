/**
 *  Copyright 2026 Lily Awertnex
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

/**
 *  @file fossil_engine.h
 *
 *  @brief engine's API main header; include everything except plugins at
 *  'plugins/' and dependencies at 'external/'.
 *
 *  any new headers created that belong to the engine's API should be included
 *  here.
 */

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused"

#ifndef FSL_FOSSIL_ENGINE_H
#define FSL_FOSSIL_ENGINE_H

#include "common/feature_macros.h"
#include "common/api.h"
#include "common/common.h"
#include "common/common_values.h"
#include "common/config.h"
#include "common/diagnostics.h"
#include "common/engine_info.h"
#include "common/limits.h"
#include "common/platform.h"
#include "common/session.h"
#include "common/types.h"

#include "debug/debug_assert.h"
#include "debug/debug_static_assert.h"

#include "assets/asset_types.h"
#include "assets/assets.h"
#include "assets/mesh/mesh.h"
#include "debug/debug_assert.h"
#include "debug/debug_static_assert.h"
#include "engine/engine.h"
#include "engine/engine_assets.h"
#include "file_io/file_io.h"
#include "input/input.h"
#include "input/input_key_codes.h"
#include "logger/logger.h"
#define FSL_MATH_INCLUDE_ALL
#include "math/math.h"
#include "math/matrix.h"
#include "math/trigonometry.h"
#include "math/vector.h"
#include "memory/memory.h"
#include "memory/memory_types.h"
#include "physics/collision.h"
#include "physics/physics_types.h"
#include "physics/transform.h"
#include "process/process.h"
#include "serialization/serialization.h"
#include "serialization/serialization_endianness.h"
#include "shaders/shader_types.h"
#include "shaders/shaders.h"
#include "string/string.h"
#include "time/time.h"
#include "ui/ui.h"
#include "ui/ui_config.h"
#include "ui/ui_element.h"
#include "ui/ui_event.h"
#include "ui/ui_types.h"

#endif /* FSL_FOSSIL_ENGINE_H */

#pragma GCC diagnostic pop /* ignored "-Wunused" */
