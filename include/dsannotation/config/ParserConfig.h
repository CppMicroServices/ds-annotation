#pragma once

#include <filesystem>
#include <optional>
#include <string>

namespace dsannotation::config {

struct ParserConfig {
    std::string outputDirectory{"."};
    std::optional<std::string> inputManifestPath{};
    std::string outputFileName{"manifest.json"};
    bool verboseOutput{true};

    // JSON formatting
    int jsonIndentation{4};
    bool compactJson{false};


    std::string outputPath() const {
        std::filesystem::path dir(outputDirectory);
        std::filesystem::path file(outputFileName);
        return (dir / file).string();
    }
};

} // namespace dsannotation::config
