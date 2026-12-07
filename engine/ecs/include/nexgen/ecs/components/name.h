#ifndef NEXGEN_ECS_COMPONENTS_NAME_H
#define NEXGEN_ECS_COMPONENTS_NAME_H

#include <string>

namespace nexgen {
namespace core {
namespace ecs {

// A human-readable name for editor/debugging/inspector use.
struct Name {
    std::string value;
};

} // namespace ecs
} // namespace core
} // namespace nexgen

#endif // NEXGEN_ECS_COMPONENTS_NAME_H
