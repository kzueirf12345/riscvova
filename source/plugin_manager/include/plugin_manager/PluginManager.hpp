#pragma once

#include <expected>
#include <filesystem>
#include <memory>
#include <vector>

#include <common/Error.hpp>
#include <isa/plugin/IInstructionDecoder.hpp>

namespace rvv::plugins {

class CompositeDecoder;

class PluginManager {
public:
    PluginManager();
    ~PluginManager();

    [[nodiscard]] std::expected<void, error::Error>
    StartLoading() noexcept;
    [[nodiscard]] std::expected<void, error::Error>
    Load(const std::filesystem::path& path);
    [[nodiscard]] std::expected<void, error::Error>
    LoadDirectory(const std::filesystem::path& directory);
    [[nodiscard]] std::expected<void, error::Error>
    EndLoading();

    // Precondition: EndLoading()
    [[nodiscard]] const isa::IInstructionDecoder*
    GetDecoder() const noexcept;

private:
    struct CloseLibrary {
        void
        operator()(void* library) const noexcept;
    };
    // Destroy the registered decoders before dlclose runs.
    std::vector<std::unique_ptr<void, CloseLibrary>> libraries_;
    std::unique_ptr<CompositeDecoder> decoder_;
    bool ready_ = false;
};

} // namespace rvv::plugins
