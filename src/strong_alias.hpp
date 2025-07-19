#pragma once
#include <concepts>
#include <compare>

namespace alias 
{
namespace properties
{
struct DefaultInitalized {}; // starts with 0
struct Addable {}; // a + b
struct Subtractable {}; // a - b
struct Incrementable {}; // ++a
struct Decrementable {}; // --a
struct Comparable {}; // <=>
struct ImplicitAddition {}; // a + 3
struct ImplicitSubtraction {}; // a - 4

struct All :
    DefaultInitalized,
    Addable,
    Subtractable,
    Incrementable,
    Decrementable,
    Comparable,
    ImplicitAddition,
    ImplicitSubtraction {};
}

template <typename T, typename... Allowed>
concept HasPropety = ((std::is_base_of_v<T, Allowed> || std::is_same_v<T, Allowed>) || ...);


template <typename ValueType, typename Tag, typename... Properties>
class StrongAlias 
{
    static_assert(std::is_arithmetic_v<ValueType> && "Strong alias is properly defined only for the numeric types");
public:

    explicit StrongAlias(ValueType const value_arg) : value{value_arg} {}
    StrongAlias() requires HasPropety<properties::DefaultInitalized, Properties...> :
        value{0}
    {}

   StrongAlias operator+(StrongAlias const& rhs) const requires HasPropety<properties::Addable, Properties...> 
   {
        return StrongAlias{value + rhs.value};
   }

   StrongAlias operator-(StrongAlias const& rhs) const requires HasPropety<properties::Subtractable, Properties...> 
   {
        return StrongAlias{value - rhs.value};
   }

    StrongAlias operator--() requires HasPropety<properties::Decrementable, Properties...>
    {
       return StrongAlias{--value};
    }

    StrongAlias operator++() requires HasPropety<properties::Incrementable, Properties...>
    {
       return StrongAlias{++value};
    }

    StrongAlias operator+(ValueType const rhs) const requires HasPropety<properties::ImplicitAddition, Properties...>
    {
        return StrongAlias {value + rhs};
    }

    StrongAlias operator-(ValueType const rhs) const requires HasPropety<properties::ImplicitSubtraction, Properties...>
    {
        return StrongAlias {value - rhs};
    }

    auto operator<=>(StrongAlias const& rhs) const requires HasPropety<properties::Comparable, Properties...> = default;

   [[nodiscard]] ValueType get() const
    {
        return value;
    }
private:
    ValueType value;
};
}

#define CONCAT(A, B) A ## B

// Usage example: DECLARE_STRONG_TYPE(std::uint32_t, XIndex, properties::DefaultInitalized, properties::Incrementable)
#define DECLARE_STRONG_TYPE(type, name, ...) using name = ::alias::StrongAlias<type, struct CONCAT(_TAG_, name), __VA_ARGS__>

