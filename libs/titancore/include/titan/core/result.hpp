#pragma once

#include <type_traits>
#include <utility>
#include <variant>

#include "titan/core/error.hpp"

namespace titan::core
{
    template <typename T>
    class Result final
    {
    public:
        using ValueType = T;

        Result(T value)
            : m_storage(std::move(value))
        {
        }

        Result(Error error)
            : m_storage(std::move(error))
        {
        }

        [[nodiscard]] bool isOk() const noexcept
        {
            return std::holds_alternative<T>(m_storage);
        }

        [[nodiscard]] explicit operator bool() const noexcept
        {
            return isOk();
        }

        [[nodiscard]] T& value()
        {
            return std::get<T>(m_storage);
        }

        [[nodiscard]] const T& value() const
        {
            return std::get<T>(m_storage);
        }

        [[nodiscard]] Error& error()
        {
            return std::get<Error>(m_storage);
        }

        [[nodiscard]] const Error& error() const
        {
            return std::get<Error>(m_storage);
        }

    private:
        std::variant<T, Error> m_storage;
    };
}