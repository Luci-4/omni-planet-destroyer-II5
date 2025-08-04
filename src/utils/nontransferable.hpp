#pragma once

namespace utils
{

class nonmovable 
{
public:
    nonmovable() = default;
    nonmovable(nonmovable&&) = delete;
    nonmovable& operator=(nonmovable&&) = delete;
};

class noncopyable
{
public:
    noncopyable() = default;
    noncopyable(noncopyable const&) = delete;
    noncopyable& operator=(noncopyable const&) = delete;
};

class nontransferable : public noncopyable, public nonmovable {};

} // namespace utils

