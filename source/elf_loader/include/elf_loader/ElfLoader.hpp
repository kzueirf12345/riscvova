#pragma once

#include <elf.h>
#include <expected>
#include <string>

#include <common/Error.hpp>

namespace rvv::elf {

[[nodiscard]] std::expected<Elf32_Ehdr, error::Error> 
loadHeader(const std::string& path);

} // namespace rvv::elf
