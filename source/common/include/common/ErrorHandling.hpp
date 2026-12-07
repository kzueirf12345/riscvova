#pragma once

#include <expected>
#include <string_view>

#include <common/Error.hpp>

namespace rvv::error {

std::unexpected<Error>
ReportFailure(
    std::string_view operation, Error code, std::string_view detail = {}
) noexcept;

} // namespace rvv::error

#define RVV_$CHECK_RESULT$(result, expression_text, ...)                                           \
    do                                                                                             \
    {                                                                                              \
        const auto& rvv_checked_result = (result);                                                 \
        if (!rvv_checked_result)                                                                   \
        {                                                                                          \
            const auto rvv_failure =                                                               \
                ::rvv::error::ReportFailure(expression_text, rvv_checked_result.error());          \
            __VA_OPT__({ __VA_ARGS__ })                                                            \
            return rvv_failure;                                                                    \
        }                                                                                          \
    } while (false)

// Evaluate the call once. Optional cleanup statements run only on failure.
#define RVV_RETURN_IF_ERROR(expression, ...)                                                       \
    RVV_$CHECK_RESULT$((expression), #expression __VA_OPT__(,) __VA_ARGS__)

#define RVV_$JOIN_IMPL$(first, second) first##second
#define RVV_$JOIN$(first, second) RVV_$JOIN_IMPL$(first, second)

#define RVV_$ASSIGN_OR_RETURN$(target, expression, expression_text, result)                        \
    auto result = (expression);                                                                    \
    RVV_$CHECK_RESULT$(result, expression_text);                                                   \
    target = *std::move(result)

// Declare or assign the value in the current scope. Use braces in control-flow bodies.
#define RVV_ASSIGN_OR_RETURN(target, expression)                                                   \
    RVV_$ASSIGN_OR_RETURN$(target, (expression), #expression, RVV_$JOIN$(rvv_result_, __LINE__))
