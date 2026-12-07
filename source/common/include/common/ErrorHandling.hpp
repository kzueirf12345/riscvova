#pragma once

#include <expected>
#include <source_location>
#include <string_view>

#include <common/Error.hpp>

namespace rvv::error {

std::unexpected<Error>
ReportFailure(
    Error code, std::string_view detail = {},
    std::source_location location = std::source_location::current()
) noexcept;

} // namespace rvv::error

#define RVV_$CHECK_RESULT$(result, ...)                                                            \
    do                                                                                             \
    {                                                                                              \
        const auto& rvv_checked_result = (result);                                                 \
        if (!rvv_checked_result)                                                                   \
        {                                                                                          \
            const auto rvv_failure =                                                               \
                ::rvv::error::ReportFailure(rvv_checked_result.error());                           \
            __VA_OPT__({ __VA_ARGS__ })                                                            \
            return rvv_failure;                                                                    \
        }                                                                                          \
    } while (false)


#define RVV_RETURN_IF_ERROR(expression, ...)                                                       \
    RVV_$CHECK_RESULT$((expression) __VA_OPT__(,) __VA_ARGS__)

#define RVV_$JOIN_IMPL$(first, second) first##second
#define RVV_$JOIN$(first, second) RVV_$JOIN_IMPL$(first, second)

#define RVV_$ASSIGN_OR_RETURN$(target, expression, result)                                         \
    auto result = (expression);                                                                    \
    RVV_$CHECK_RESULT$(result);                                                                    \
    target = *std::move(result)

#define RVV_ASSIGN_OR_RETURN(target, expression)                                                   \
    RVV_$ASSIGN_OR_RETURN$(target, (expression), RVV_$JOIN$(rvv_result_, __LINE__))
