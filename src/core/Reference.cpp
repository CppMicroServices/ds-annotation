#include "dsannotation/core/Reference.h"

namespace dsannotation::core {

Reference::Reference(std::string name, std::string interface)
    : name_(std::move(name)), interface_(std::move(interface)), attributes_(nlohmann::json::object()) {}

void Reference::setAttributes(nlohmann::json attributes) {
    attributes_ = std::move(attributes);
}

} // namespace dsannotation::core
