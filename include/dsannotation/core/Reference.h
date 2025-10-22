#pragma once

#include <string>
#include <utility>
#include <vector>
#include "nlohmann/json.hpp"

namespace dsannotation::core {

class Reference {
public:
    Reference(std::string name, std::string interface);

    void setAttributes(nlohmann::json attributes);

    const std::string& name() const noexcept { return name_; }
    const std::string& interface() const noexcept { return interface_; }
    const nlohmann::json& attributes() const noexcept { return attributes_; }
    bool hasAttributes() const noexcept { return !attributes_.empty(); }

private:
    std::string name_;
    std::string interface_;
    nlohmann::json attributes_;
};

using ReferenceList = std::vector<Reference>;

} // namespace dsannotation::core
