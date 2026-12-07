#include <plugin_manager/PluginManager.hpp>

#include "CompositeDecoder.hpp"

#include <algorithm>
#include <dlfcn.h>
#include <new>
#include <stdexcept>
#include <utility>

#include <common/ErrorHandling.hpp>
#include <isa/plugin/PluginApi.hpp>

namespace {

template <typename Symbol>
[[nodiscard]] std::expected<Symbol, rvv::error::Error>
FindSymbol(void* library, const char* name)
{
    dlerror();
    const auto symbol = reinterpret_cast<Symbol>(dlsym(library, name));
    if (const char* const detail = dlerror())
    {
        return rvv::error::ReportFailure(
            "resolve plugin symbol", rvv::error::Error::PluginFactoryMissing, detail
        );
    }
    if (!symbol)
    {
        return rvv::error::ReportFailure(
            "resolve plugin symbol", rvv::error::Error::PluginFactoryMissing, name
        );
    }
    return symbol;
}

} // namespace

namespace rvv::plugins {

PluginManager::PluginManager() = default;
PluginManager::~PluginManager() = default;

std::expected<void, error::Error>
PluginManager::StartLoading() noexcept try
{
    if (decoder_)
    {
        return std::unexpected(error::Error::PluginManagerAlreadyStarted);
    }
    decoder_ = std::make_unique<CompositeDecoder>();
    return {};
}
catch (const std::bad_alloc&)
{
    return std::unexpected(error::Error::OutOfMemory);
}

std::expected<void, error::Error>
PluginManager::Load(const std::filesystem::path& path) try
{
    if (!decoder_ || ready_)
    {
        return std::unexpected(error::Error::PluginLoadingNotActive);
    }

    std::unique_ptr<void, CloseLibrary> library(dlopen(path.c_str(), RTLD_NOW | RTLD_LOCAL));
    if (!library)
    {
        const char* const detail = dlerror();
        return error::ReportFailure(
            "open plugin library", error::Error::PluginLibraryOpenFailed, detail ? detail : ""
        );
    }

    RVV_ASSIGN_OR_RETURN(
        const auto create, FindSymbol<isa::CreateDecoderV1>(library.get(), isa::CREATE_DECODER_V1)
    );

    std::unique_ptr<isa::IPluginDecoder> decoder(create());
    if (!decoder)
    {
        return std::unexpected(error::Error::PluginDecoderCreationFailed);
    }

    libraries_.push_back(std::move(library));
    RVV_RETURN_IF_ERROR(decoder_->Add(std::move(decoder)),
        decoder.reset();
        libraries_.pop_back();
    );

    return {};
}
catch (const std::bad_alloc&)
{
    return std::unexpected(error::Error::OutOfMemory);
}
catch (const std::length_error&)
{
    return std::unexpected(error::Error::PluginLimitExceeded);
}
catch (const std::filesystem::filesystem_error& failure)
{
    return error::ReportFailure("prepare plugin path", error::Error::PluginPathInvalid, failure.what());
}

std::expected<void, error::Error>
PluginManager::LoadDirectory(const std::filesystem::path& directory) try
{
    if (!decoder_ || ready_)
    {
        return std::unexpected(error::Error::PluginLoadingNotActive);
    }

    std::vector<std::filesystem::path> paths;
    for (const auto& entry : std::filesystem::directory_iterator(directory))
    {
        if (entry.path().extension() == ".so" && entry.is_regular_file())
        {
            paths.push_back(entry.path());
        }
    }

    if (paths.empty())
    {
        return std::unexpected(error::Error::NoInstructionPlugins);
    }

    std::ranges::sort(paths);

    const auto previous_count = libraries_.size();
    for (const auto& path : paths)
    {
        RVV_RETURN_IF_ERROR(Load(path),
            while (libraries_.size() > previous_count)
            {
                decoder_->RemoveLast();
                libraries_.pop_back();
            }
        );
    }
    return {};
}
catch (const std::filesystem::filesystem_error& failure)
{
    return error::ReportFailure(
        "scan plugin directory", error::Error::PluginDirectoryScanFailed, failure.what()
    );
}
catch (const std::bad_alloc&)
{
    return std::unexpected(error::Error::OutOfMemory);
}
catch (const std::length_error&)
{
    return std::unexpected(error::Error::PluginLimitExceeded);
}

std::expected<void, error::Error>
PluginManager::EndLoading()
{
    if (!decoder_ || ready_)
    {
        return std::unexpected(error::Error::PluginLoadingNotActive);
    }
    if (libraries_.empty())
    {
        return std::unexpected(error::Error::NoInstructionPlugins);
    }

    RVV_RETURN_IF_ERROR(decoder_->ValidateEncodings());

    ready_ = true;
    return {};
}

const isa::IInstructionDecoder*
PluginManager::GetDecoder() const noexcept
{
    return ready_ ? decoder_.get() : nullptr;
}

void
PluginManager::CloseLibrary::operator()(void* const library) const noexcept
{
    dlclose(library);
}

} // namespace rvv::plugins
