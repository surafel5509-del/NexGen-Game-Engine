#ifndef NEXGEN_ECS_ENTITY_H
#define NEXGEN_ECS_ENTITY_H

#include <cstdint>

namespace nexgen {
namespace core {
namespace ecs {

// An entity is a stable 64-bit id. 0 is reserved as "null/invalid".
using Entity = uint64_t;
constexpr Entity kNullEntity = 0;

} // namespace ecs
} // namespace core
} // namespace nexgen

#endif // NEXGEN_ECS_ENTITY_H
